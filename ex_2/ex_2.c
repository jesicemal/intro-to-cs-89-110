#include <stdio.h>
#include <math.h>

void menu() {
    char x;
    printf(" Choose an option:\n 1. hexadecimal to Decimal\n 2. Decimal to Base\n 3. Base to Decimal\n 4. PLUS\n 5. Shape\n 6. Count bits\n 7. Exit\n ");
    scanf("%c", &x);
    switch (x)
    {
    case '1': 
        break;
    default:
        break;
    }
    if (x == '1') {
        char hex;
        double decimal = 0;
        int p = 0;
        int r=0;
        printf("Enter a reversed number in base 16:\n");
        scanf(" %c", &hex);
        while (hex != '\n') {
            if (hex >= 48 && hex <= 58) {
                r = (hex - 48);
            }
            if (hex >= 65 && hex <= 70)
            {
                r = (hex - 65 + 10);
            }
            if (hex >= 97 && hex <= 102) 
            {
                r = (hex - 97 + 10);
            }
            scanf("%c", &hex);
            decimal = decimal + r * pow(16, p);
          ++p;
        }
        printf("%.f", decimal);
    }
   

    }


void main() {
    menu();


}