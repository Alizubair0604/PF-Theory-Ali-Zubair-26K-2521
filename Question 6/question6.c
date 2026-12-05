#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned long long sum;
    unsigned long long a;
    unsigned long long b;
} CubePair;

static unsigned long long cube_ull(unsigned long long x) {
    return x * x * x;
}

static int cmp_pair(const void *p1, const void *p2) {
    const CubePair *x = (const CubePair *)p1;
    const CubePair *y = (const CubePair *)p2;
    if (x->sum < y->sum) {
        return -1;
    }
    if (x->sum > y->sum) {
        return 1;
    }
    if (x->a != y->a) {
        return (x->a < y->a) ? -1 : 1;
    }
    return (x->b < y->b) ? -1 : (x->b > y->b);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <N>\n", argv[0]);
        return 1;
    }

    int target_n = atoi(argv[1]);
    if (target_n < 1) {
        printf("Error: N must be at least 1.\n");
        return 1;
    }

    unsigned long long bound = 2;
    unsigned long long prev_found = 0;
    int found_count = 0;

    while (found_count < target_n) {
        size_t cap = 64;
        size_t len = 0;
        CubePair *list = (CubePair *)malloc(cap * sizeof(CubePair));
        if (!list) {
            printf("Error: memory allocation failed.\n");
            return 1;
        }

        unsigned long long max_sum = cube_ull(bound);
        for (unsigned long long a = 1; a <= bound; a++) {
            unsigned long long ca = cube_ull(a);
            if (ca > max_sum) {
                break;
            }
            for (unsigned long long b = a; b <= bound; b++) {
                unsigned long long s = ca + cube_ull(b);
                if (s > max_sum) {
                    break;
                }
                if (len == cap) {
                    cap *= 2;
                    CubePair *grown = (CubePair *)realloc(list, cap * sizeof(CubePair));
                    if (!grown) {
                        free(list);
                        printf("Error: realloc failed.\n");
                        return 1;
                    }
                    list = grown;
                }
                list[len].sum = s;
                list[len].a = a;
                list[len].b = b;
                len++;
            }
        }

        qsort(list, len, sizeof(CubePair), cmp_pair);

        size_t i = 0;
        while (i < len && found_count < target_n) {
            size_t j = i + 1;
            while (j < len && list[j].sum == list[i].sum) {
                j++;
            }
            size_t group_sz = j - i;
            if (group_sz >= 2 && list[i].sum > prev_found) {
                found_count++;
                prev_found = list[i].sum;
                printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                       found_count,
                       list[i].sum,
                       list[i].a, list[i].b,
                       list[i + 1].a, list[i + 1].b);
            }
            i = j;
        }

        free(list);
        bound *= 2;
    }

    return 0;
}