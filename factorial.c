#include <stdio.h>
#include <stdlib.h>
#include <mem.h>
#include <stdbool.h>
#include <assert.h>
#include <unistd.h>

#include <time.h>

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

void writeByte(char c, char* buffer, unsigned *pos) {
    buffer[(*pos)++] = c + '0';
}

void printResult(largeNumber number) {
    unsigned pos = 0;
    char buffer[4000];

    for (size_t i = 0; i < number.size; i++) {
        char current = number.digits[i];
        writeByte(current, buffer, &pos);

        if (pos > 3500) {
            write(STDOUT_FILENO, buffer, pos);
            pos = 0;
        }
    }

    if (pos > 0) {
        write(STDOUT_FILENO, buffer, pos);
    }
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
    clock_t start, end;
    double cpu_time_ms;

    start = clock();

    largeNumber number = factorial(10000);
    
    end = clock();
    cpu_time_ms = ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;

    printf("Tiempo de ejecucion: %.5f ms\n", cpu_time_ms);

    printResult(number);
    freeNumber(&number);

    return 0;
}