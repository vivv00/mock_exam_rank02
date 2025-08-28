#include <stdio.h>

/* Your function */
void    ft_swap(int *a, int *b);

/* Test helper */
void    test_swap(int x, int y, int expected_x, int expected_y)
{
    printf("Before: x = %d, y = %d\n", x, y);
    ft_swap(&x, &y);
    printf("After : x = %d, y = %d\n", x, y);

    if (x == expected_x && y == expected_y)
        printf("Result : PASSED ✅\n\n");
    else
        printf("Result : FAILED ❌ (expected x=%d, y=%d)\n\n",
               expected_x, expected_y);
}

/* Main */
int main(void)
{
    test_swap(24, 42, 42, 24);
    test_swap(0, 0, 0, 0);
    test_swap(-5, 10, 10, -5);
    test_swap(123456, -987654, -987654, 123456);

    return 0;
}
