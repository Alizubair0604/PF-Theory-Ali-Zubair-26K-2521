#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14
#endif

typedef struct {
    float *flat_re;
    float *flat_im;
    float ***re;
    float ***im;
    int n;
} Vol3D;

static int is_pow2(int x) {
    return x > 0 && (x & (x - 1)) == 0;
}

void fft1D(float *real, float *imag, int n) {
    if (n <= 1) {
        return;
    }
    if (!is_pow2(n)) {
        float *out_r = (float *)calloc((size_t)n, sizeof(float));
        float *out_i = (float *)calloc((size_t)n, sizeof(float));
        for (int k = 0; k < n; k++) {
            for (int t = 0; t < n; t++) {
                double ang = -2.0 * M_PI * k * t / n;
                double c = cos(ang);
                double s = sin(ang);
                out_r[k] += (float)(real[t] * c - imag[t] * s);
                out_i[k] += (float)(real[t] * s + imag[t] * c);
            }
        }
        for (int k = 0; k < n; k++) {
            real[k] = out_r[k];
            imag[k] = out_i[k];
        }
        free(out_r);
        free(out_i);
        return;
    }

    int j = 0;
    for (int i = 1; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            float tr = real[i];
            real[i] = real[j];
            real[j] = tr;
            float ti = imag[i];
            imag[i] = imag[j];
            imag[j] = ti;
        }
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = -2.0 * M_PI / len;
        double wlen_r = cos(ang);
        double wlen_i = sin(ang);
        for (int i = 0; i < n; i += len) {
            double wr = 1.0, wi = 0.0;
            for (int k = 0; k < len / 2; k++) {
                int u = i + k;
                int v = u + len / 2;
                double tr = wr * real[v] - wi * imag[v];
                double ti = wr * imag[v] + wi * real[v];
                real[v] = (float)(real[u] - tr);
                imag[v] = (float)(imag[u] - ti);
                real[u] = (float)(real[u] + tr);
                imag[u] = (float)(imag[u] + ti);
                double next_r = wr * wlen_r - wi * wlen_i;
                wi = wr * wlen_i + wi * wlen_r;
                wr = next_r;
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int n) {
    for (int r = 0; r < n; r++) {
        fft1D(real_sheet[r], imag_sheet[r], n);
    }

    float *col_r = (float *)malloc((size_t)n * sizeof(float));
    float *col_i = (float *)malloc((size_t)n * sizeof(float));
    for (int c = 0; c < n; c++) {
        for (int r = 0; r < n; r++) {
            col_r[r] = real_sheet[r][c];
            col_i[r] = imag_sheet[r][c];
        }
        fft1D(col_r, col_i, n);
        for (int r = 0; r < n; r++) {
            real_sheet[r][c] = col_r[r];
            imag_sheet[r][c] = col_i[r];
        }
    }
    free(col_r);
    free(col_i);
}

static float ***map_3d(float *flat, int n) {
    float ***cube = (float ***)malloc((size_t)n * sizeof(float **));
    for (int s = 0; s < n; s++) {
        cube[s] = (float **)malloc((size_t)n * sizeof(float *));
        for (int r = 0; r < n; r++) {
            size_t offset = (size_t)s * (size_t)n * (size_t)n + (size_t)r * (size_t)n;
            cube[s][r] = &flat[offset];
        }
    }
    return cube;
}

static void unmap_3d(float ***cube, int n) {
    if (!cube) {
        return;
    }
    for (int s = 0; s < n; s++) {
        free(cube[s]);
    }
    free(cube);
}

static int alloc_vol(Vol3D *v, int n) {
    size_t total = (size_t)n * (size_t)n * (size_t)n;
    v->n = n;
    v->flat_re = (float *)calloc(total, sizeof(float));
    v->flat_im = (float *)calloc(total, sizeof(float));
    if (!v->flat_re || !v->flat_im) {
        return 0;
    }
    v->re = map_3d(v->flat_re, n);
    v->im = map_3d(v->flat_im, n);
    return (v->re != NULL && v->im != NULL);
}

static void free_vol(Vol3D *v) {
    unmap_3d(v->re, v->n);
    unmap_3d(v->im, v->n);
    free(v->flat_re);
    free(v->flat_im);
}

int main(void) {
    FILE *fp = fopen("grid3d.txt", "r");
    if (!fp) {
        printf("Error: cannot open grid3d.txt\n");
        return 1;
    }

    int n = 0;
    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        printf("Error: invalid N in grid3d.txt\n");
        fclose(fp);
        return 1;
    }

    Vol3D orig = {0}, trans = {0};
    if (!alloc_vol(&orig, n) || !alloc_vol(&trans, n)) {
        printf("Error: allocation failed.\n");
        free_vol(&orig);
        free_vol(&trans);
        fclose(fp);
        return 1;
    }

    size_t total = (size_t)n * (size_t)n * (size_t)n;
    for (size_t idx = 0; idx < total; idx++) {
        fscanf(fp, "%f", &orig.flat_re[idx]);
        orig.flat_im[idx] = 0.0f;
    }
    fclose(fp);

    /* Stage 1: 2D FFT on each XY sheet */
    for (int z = 0; z < n; z++) {
        fft2D(orig.re[z], orig.im[z], n);
    }

    /* Stage 2: Transpose volume so Transposed[z][y][x] = Original[x][y][z] */
    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            for (int z = 0; z < n; z++) {
                trans.re[z][y][x] = orig.re[x][y][z];
                trans.im[z][y][x] = orig.im[x][y][z];
            }
        }
    }

    /* Stage 3: 2D FFT across transposed sheets */
    for (int z = 0; z < n; z++) {
        fft2D(trans.re[z], trans.im[z], n);
    }

    printf("Magnitude spectrum at z = 0:\n");
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float re_val = trans.re[0][y][x];
            float im_val = trans.im[0][y][x];
            float mag = sqrtf(re_val * re_val + im_val * im_val);
            printf("%8.3f ", mag);
        }
        printf("\n");
    }

    free_vol(&orig);
    free_vol(&trans);
    return 0;
}