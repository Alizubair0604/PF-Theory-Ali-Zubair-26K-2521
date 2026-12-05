#include <stdio.h> 
#include<stdlib.h>

static int **make_grid(int n) {

    int **grid = (int **)malloc((size_t)n * sizeof(int *));

    if (!grid) {

        return NULL;
    }

    for (int r = 0; r < n; r++) {

        grid[r] = (int *)malloc((size_t)n * sizeof(int));
        if (!grid[r]) {
            for (int k = 0; k < r; k++) {
                free(grid[k]);
            }
            free(grid);
            return NULL;
        }
    }
    return grid;
}

static void drop_grid(int **grid, int n) {

    if (!grid) {
        return;
    }
    for (int r = 0; r < n; r++) {
        free(grid[r]);
    }

    free(grid);
}

static int live_around(int **g, int n, int row, int col) {
    int count = 0;

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {

            if (dr == 0 && dc == 0) {
                continue;
            }
            int nr = row + dr;
            int nc = col + dc;

            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                count += g[nr][nc];
            }
        }
    }
    return count;
}


int main(int argumentcount, char *argumentvector[]) {
    if (argumentcount != 2) {
        printf("Error: pass input file path. Example: %s input1.txt\n", argumentvector[0]);
        return 1;
    }

    FILE *fp = fopen(argumentvector[1], "r");
    if (!fp) {
        printf("Error: could not open %s\n", argumentvector[1]);
        return 1;
    }

    int n = 0, gens = 0;
    if (fscanf(fp, "%d %d", &n, &gens) != 2 || n <= 0 || gens < 0) {
        printf("Error: invalid grid size or generation count.\n");
        fclose(fp);
        return 1;
    }

    int **curr = make_grid(n);
    int **next = make_grid(n);
    if (!curr || !next) {
        printf("Error: memory allocation failed.\n");
        drop_grid(curr, n);
        drop_grid(next, n);
        fclose(fp);
        return 1;
    }

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            fscanf(fp, "%d", &curr[r][c]);
        }
    }
    fclose(fp);

    for (int step = 0; step < gens; step++) {
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                int nb = live_around(curr, n, r, c);
                if (curr[r][c] == 1) {
                    next[r][c] = (nb == 2 || nb == 3) ? 1 : 0;
                } else {
                    next[r][c] = (nb == 3) ? 1 : 0;
                }
            }
        }
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                curr[r][c] = next[r][c];
            }
        }
    }

    printf("Grid after %d generations:\n", gens);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            printf("%d ", curr[r][c]);
        }
        printf("\n");
    }

    drop_grid(curr, n);
    drop_grid(next, n);
    return 0;
}

