#include "calculator.h"
#include <math.h>
#include <limits.h>
#include <stddef.h>

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

double square_root(double n) {
    return sqrt(n);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

long modulo(long a, long b) {
    if (b == -1) {
        return 0;
    }

    return a % b;
}

long gcd(long a, long b) {
    if (a < 0 || b < 0) {
        return -1;
    }

    while (b != 0) {
        long temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

long gcd_many(const long *numbers, int count) {
    if (numbers == NULL || count <= 0) {
        return -1;
    }

    long result = 0;

    for (int i = 0; i < count; i++) {
        if (numbers[i] < 0) {
            return -1;
        }

        result = gcd(result, numbers[i]);
    }

    return result;
}

int is_anagram(const char *s1, const char *s2) {
    size_t frequency[UCHAR_MAX + 1] = {0};

    while (*s1 != '\0') {
        frequency[(unsigned char)*s1]++;
        s1++;
    }

    while (*s2 != '\0') {
        unsigned char c = (unsigned char)*s2;

        if (frequency[c] == 0) {
            return 0;
        }

        frequency[c]--;
        s2++;
    }

    for (int i = 0; i <= UCHAR_MAX; i++) {
        if (frequency[i] != 0) {
            return 0;
        }
    }

    return 1;
}
