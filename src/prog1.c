#include <stdio.h>
#include "contract.h"

int main(void) {
    int cmd;
    while (scanf("%d", &cmd) == 1) {
        if (cmd == 1) {
            float a, b, e;
            if (scanf("%f %f %f", &a, &b, &e) == 3) {
                printf("SinIntegral: %f\n", SinIntegral(a, b, e));
            }
        } else if (cmd == 2) {
            float a, b;
            if (scanf("%f %f", &a, &b) == 2) {
                printf("Square: %f\n", Square(a, b));
            }
        } else {
            printf("Unknown command\n");
        }
    }
    return 0;
}