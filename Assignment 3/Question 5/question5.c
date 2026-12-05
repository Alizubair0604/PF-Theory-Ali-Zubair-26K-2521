/*
 * Name = Ali Zubair
 * roll= 26K-2521  (Bds 1A)
 * Pattern Description (Question 5):
 * Prints a star-shaped outline pattern for odd values of N.
 * Centered horizontally around the midpoint, with an upper point,
 * horizontal side extensions, and two lower angled legs.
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

    int rows = n + 4;
    int cols = n * 2 + 5;
    int mid = cols / 2;
    int arm_row = rows / 2 - 1;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int dist = abs(c - mid);
            int print_star = 0;

            if (r < arm_row && dist == r) {
                print_star = 1;
            } else if (r == arm_row && dist <= mid - 1 && dist >= 2) {
                print_star = 1;
            } else if (r > arm_row) {
                int leg_spread = 2 + (r - arm_row);
                if (dist == leg_spread || dist == leg_spread + 2) {
                    print_star = 1;
                }
            }

            printf("%c", print_star ? '*' : ' ');
        }
        printf("\n");
    }

    return 0;
}