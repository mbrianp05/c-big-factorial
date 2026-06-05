#include <stdio.h>
#include <stdlib.h>
#include <mem.h>
#include <stdbool.h>
#include <assert.h>

typedef struct largeNumber largeNumber;
struct largeNumber {
    size_t size;
    char* digits;
};

void largeNumberTimesInt(largeNumber number, int factor) {
    size_t upperindex = number.size;
    unsigned carry = 0;

    while (upperindex > 0) {
        size_t i = upperindex - 1;
        char current = number.digits[i];
        unsigned product = current * factor;
        unsigned sum = product + carry;
        unsigned unit = sum % 10;

        carry = sum / 10;
        number.digits[i] = unit;

        upperindex--;
    }

    assert(carry == 0);
}

void freeNumber(largeNumber* number) {
    if (number) {
        number->size = 0;
        free(number->digits);
    }
}

void printResult(largeNumber number) {
    unsigned writtenBytes = 0;
    // +1 por el caracter de terminación
    char output[number.size + 1];

    memset(output, 0, number.size + 1);

    // Pasar todos los digitos a su representación ASCII
    // para hacer un solo printf
    for (size_t i = 0; i < number.size; i++) {
        char current = number.digits[i];
        output[writtenBytes++] = current + '0';
    }


    printf("%s", output);
}

size_t count(unsigned n) {
    unsigned h = n;
    size_t c = 1;

    while (h / 10 > 0) {
        h /= 10;

        c++;
    }

    return c;
}

size_t calcPesimisticFactorialSize(unsigned n) {
    size_t size = 0;

    for (size_t i = 1; i <= n; i++) {
        size += count(i);
    }

    return size;
}

void resizeResult(largeNumber* number) {
    size_t start = 0;
    bool foundnonzero = false;

    for (size_t i = 0; i < number->size; i++) {
        char current = number->digits[i];

        if (current != 0 && !foundnonzero) {
            foundnonzero = true;
        }

        if (foundnonzero) {
            start = i;
            break;
        }
    }

    size_t newlen = number->size - start;
    memcpy(number->digits, number->digits + start, newlen);
    number->digits = realloc(number->digits, sizeof(char[newlen]));

    number->size = newlen;
}

largeNumber factorial(unsigned n) {
    size_t size = calcPesimisticFactorialSize(n);
    char* buffer = malloc(sizeof(char[size]));

    if (!buffer) {
        fputs("No se pudo reservar la memoria suficiente para almacenar el número", stderr);
        exit(1);
    }

    memset(buffer, 0, size);
    buffer[size - 1] = 1;

    largeNumber number = {
        .size=size,
        .digits=buffer,
    };
    
    for (size_t i = 2; i <= n; i++) {
        largeNumberTimesInt(number, i);
    }

    resizeResult(&number);

    return number;
}

int main() {
    largeNumber number = factorial(1000);
    printResult(number);
    freeNumber(&number);

    return 0;
}