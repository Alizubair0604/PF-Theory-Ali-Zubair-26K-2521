/*
 * Name = Ali Zubair
 * BDS 1A
 * roll = 26K-2521
 * Prints a symmetric pentagon-shaped outline using '*' characters for odd N.
 * The top vertex sits centered horizontally near the top row, expanding outward
 * along angled upper sides toward a horizontal base near the bottom.
 * Horizontal symmetry is centered around index (cols - 1) / 2.
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    printf("Enter an odd value of N: ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) {
        printf("Error: N must be an odd integer >= 3.\n");
        return 1;
    }

    int height = n + 2;
    int width = n * 2 + 1;
    int mid = width / 2;

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            int offset = abs(c - mid);
            int is_top_edge = (r <= mid && offset == r);
            int is_side_wall = (r > mid && r < height - 1 && offset == mid);
            int is_bottom_base = (r == height - 1 && offset <= mid);

            if (is_top_edge || is_side_wall || is_bottom_base) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}