#include <stdio.h>
#include "utils.h"

void printNum(double num) {
    if (num == (int)num) {
        printf("%d", (int)num);
    } else {
        printf("%g", num);
        // printf("%.17g", num);
        // uncomment this for 0.30000000000000004
    }
}
