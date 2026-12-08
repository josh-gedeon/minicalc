#ifndef CALCULATOR_H
#define CALCULATOR_H

double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);

double square_root(double n);
double power(double base, double exponent);

long modulo(long a, long b);
long gcd(long a, long b);
long gcd_many(const long *numbers, int count);

int is_anagram(const char *s1, const char *s2);

#endif