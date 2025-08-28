#include <stdio.h>

/* Your function */
unsigned char   ft_reverse_bits(unsigned char octet);

/* Test helper */
void    test_reverse_bits(unsigned char input, unsigned char expected)
{
    unsigned char result = ft_reverse_bits(input);

    printf("Input   : %u (0x%02X)\n", input, input);
    printf("Output  : %u (0x%02X)\n", result, result);

    if (result == expected)
        printf("Result  : PASSED ✅\n\n");
    else
        printf("Result  : FAILED ❌ (expected %u / 0x%02X)\n\n",
               expected, expected);
}

/* Main */
int main(void)
{
    test_reverse_bits(0b01000001, 0b10000010); // 65 -> 130
    test_reverse_bits(0b00000000, 0b00000000); // 0 -> 0
    test_reverse_bits(0b11111111, 0b11111111); // 255 -> 255
    test_reverse_bits(0b00001111, 0b11110000); // 15 -> 240
    test_reverse_bits(0b10101010, 0b01010101); // 170 -> 85

    return 0;
}
