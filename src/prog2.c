#include <stdio.h>
#include <windows.h>

typedef float (*integral_fn)(float, float, float);
typedef float (*square_fn)(float, float);

static int load_library(const char *path, HMODULE *handle,
                        integral_fn *sin_integral, square_fn *square) {
    if (*handle) {
        FreeLibrary(*handle);
        *handle = NULL;
    }

    *handle = LoadLibraryA(path);
    if (!*handle) {
        fprintf(stderr, "Error LoadLibrary: code %lu\n", GetLastError());
        return 0;
    }

    *sin_integral = (integral_fn)GetProcAddress(*handle, "SinIntegral");
    *square = (square_fn)GetProcAddress(*handle, "Square");
    if (!*sin_integral || !*square) {
        fprintf(stderr, "Error GetProcAddress: code %lu\n", GetLastError());
        FreeLibrary(*handle);
        *handle = NULL;
        return 0;
    }

    return 1;
}

int main(void) {
    const char *libs[2] = {"libimpl1.dll", "libimpl2.dll"};
    // индекс текущей активной библиотеки
    int current = 0;

    HMODULE handle = NULL;
    integral_fn SinIntegral = NULL;
    square_fn Square = NULL;

    if (!load_library(libs[current], &handle, &SinIntegral, &Square)) {
        return 1;
    }
    printf("Loaded %s\n", libs[current]);

    int cmd;
    while (scanf("%d", &cmd) == 1) {
        if (cmd == 0) {
            current = 1 - current;
            if (!load_library(libs[current], &handle, &SinIntegral, &Square)) {
                return 1;
            }
            printf("Switched to %s\n", libs[current]);
        } else if (cmd == 1) {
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

    // сам адрес не пустой
    if (handle) {
        FreeLibrary(handle);
    }
    return 0;
}