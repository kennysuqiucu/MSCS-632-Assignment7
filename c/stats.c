/*
 * stats.c - Procedural statistics calculator (mean, median, mode, range)
 * MSCS-632 Advanced Programming Languages
 *
 * Build: gcc -Wall -o stats stats.c
 * Run:   ./stats              (uses the built-in sample list)
 *        ./stats 4 8 15 16 23 42 8
 */
#include <stdio.h>
#include <stdlib.h>

/* Copy the values into a new heap array so the original order is kept. */
int *copy_array(const int *values, int size) {
    int *copy = malloc(size * sizeof(int));
    if (copy == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        copy[i] = values[i];
    }
    return copy;
}

/* Simple insertion sort written by hand (no qsort). */
void sort_array(int *values, int size) {
    for (int i = 1; i < size; i++) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
}

double calculate_mean(const int *values, int size) {
    long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += values[i];
    }
    return (double)sum / size;
}

/* Expects a sorted array. */
double calculate_median(const int *sorted, int size) {
    if (size % 2 == 0) {
        return (sorted[size / 2 - 1] + sorted[size / 2]) / 2.0;
    }
    return sorted[size / 2];
}

/*
 * Expects a sorted array. Finds every value that shares the highest count.
 * The modes are written into a heap array that the caller must free.
 */
int *calculate_mode(const int *sorted, int size, int *mode_count, int *max_freq) {
    int *modes = malloc(size * sizeof(int));
    if (modes == NULL) {
        return NULL;
    }
    *mode_count = 0;
    *max_freq = 0;

    int i = 0;
    while (i < size) {
        int run = 1;
        while (i + run < size && sorted[i + run] == sorted[i]) {
            run++;
        }
        if (run > *max_freq) {
            *max_freq = run;
            *mode_count = 0;
            modes[(*mode_count)++] = sorted[i];
        } else if (run == *max_freq) {
            modes[(*mode_count)++] = sorted[i];
        }
        i += run;
    }
    return modes;
}

/* Extra feature: range (max - min) of a sorted array. */
int calculate_range(const int *sorted, int size) {
    return sorted[size - 1] - sorted[0];
}

void print_array(const char *label, const int *values, int size) {
    printf("%s[", label);
    for (int i = 0; i < size; i++) {
        printf("%d%s", values[i], (i < size - 1) ? ", " : "");
    }
    printf("]\n");
}

int main(int argc, char *argv[]) {
    int sample[] = {4, 8, 15, 16, 23, 42, 8, 15, 8};
    int size;
    int *input;

    /* Read numbers from the command line, or fall back to the sample list. */
    if (argc > 1) {
        size = argc - 1;
        input = malloc(size * sizeof(int));
        if (input == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }
        for (int i = 0; i < size; i++) {
            input[i] = atoi(argv[i + 1]);
        }
    } else {
        size = sizeof(sample) / sizeof(sample[0]);
        input = copy_array(sample, size);
        if (input == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }
    }

    int *sorted = copy_array(input, size);
    if (sorted == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(input);
        return 1;
    }
    sort_array(sorted, size);

    int mode_count = 0;
    int max_freq = 0;
    int *modes = calculate_mode(sorted, size, &mode_count, &max_freq);
    if (modes == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(input);
        free(sorted);
        return 1;
    }

    printf("=== Statistics Calculator (C - Procedural) ===\n");
    print_array("Input:  ", input, size);
    print_array("Sorted: ", sorted, size);
    printf("Count:  %d\n", size);
    printf("Mean:   %.2f\n", calculate_mean(input, size));
    printf("Median: %.2f\n", calculate_median(sorted, size));
    print_array("Mode:   ", modes, mode_count);
    printf("        (appears %d time%s)\n", max_freq, max_freq == 1 ? "" : "s");
    printf("Range:  %d\n", calculate_range(sorted, size));

    /* No garbage collector in C, so every malloc gets a matching free. */
    free(input);
    free(sorted);
    free(modes);
    return 0;
}
