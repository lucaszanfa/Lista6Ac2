#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RUNS 10
#define SIZE_COUNT 3

static const int sizes[SIZE_COUNT] = {100, 1000, 10000};

int linear_search(const int *values, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (values[i] == target) {
            return i;
        }
    }
    return -1;
}

double elapsed_ms(struct timespec start, struct timespec end) {
    double seconds = (double)(end.tv_sec - start.tv_sec) * 1000.0;
    double nanos = (double)(end.tv_nsec - start.tv_nsec) / 1000000.0;
    return seconds + nanos;
}

void fill_input(int *values, int size) {
    for (int i = 0; i < size; i++) {
        values[i] = i * 2;
    }
}

void compute_stats(const double samples[RUNS], double *mean, double *stddev,
                   double *min_value, double *max_value) {
    double sum = 0.0;
    *min_value = samples[0];
    *max_value = samples[0];

    for (int i = 0; i < RUNS; i++) {
        sum += samples[i];
        if (samples[i] < *min_value) {
            *min_value = samples[i];
        }
        if (samples[i] > *max_value) {
            *max_value = samples[i];
        }
    }

    *mean = sum / RUNS;

    double variance_acc = 0.0;
    for (int i = 0; i < RUNS; i++) {
        double delta = samples[i] - *mean;
        variance_acc += delta * delta;
    }

    *stddev = sqrt(variance_acc / RUNS);
}

void benchmark_size(int size) {
    int *values = (int *)malloc((size_t)size * sizeof(int));
    if (values == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para tamanho %d\n", size);
        exit(1);
    }

    fill_input(values, size);

    int target = values[size - 1];
    double samples[RUNS];

    for (int run = 0; run < RUNS; run++) {
        struct timespec start;
        struct timespec end;
        volatile int result;

        clock_gettime(CLOCK_MONOTONIC, &start);
        result = linear_search(values, size, target);
        clock_gettime(CLOCK_MONOTONIC, &end);

        if (result != size - 1) {
            fprintf(stderr, "Resultado invalido na execucao %d para tamanho %d\n", run + 1, size);
            free(values);
            exit(1);
        }

        samples[run] = elapsed_ms(start, end);
    }

    double mean;
    double stddev;
    double min_value;
    double max_value;
    compute_stats(samples, &mean, &stddev, &min_value, &max_value);

    printf("C | tamanho=%d\n", size);
    for (int run = 0; run < RUNS; run++) {
        printf("  execucao_%02d = %.6f ms\n", run + 1, samples[run]);
    }
    printf("  media = %.6f ms\n", mean);
    printf("  desvio = %.6f ms\n", stddev);
    printf("  minimo = %.6f ms\n", min_value);
    printf("  maximo = %.6f ms\n\n", max_value);

    free(values);
}

int is_supported_size(int size) {
    for (int i = 0; i < SIZE_COUNT; i++) {
        if (sizes[i] == size) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        char *end = NULL;
        long requested_size = strtol(argv[1], &end, 10);
        if (end == argv[1] || *end != '\0' || !is_supported_size((int)requested_size)) {
            fprintf(stderr, "Uso: %s [100|1000|10000]\n", argv[0]);
            return 1;
        }
        benchmark_size((int)requested_size);
        return 0;
    }

    for (int i = 0; i < SIZE_COUNT; i++) {
        benchmark_size(sizes[i]);
    }
    return 0;
}
