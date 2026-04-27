import math
import time

RUNS = 10
SIZES = [100, 1000, 10000]


def linear_search(values, target):
    for index, value in enumerate(values):
        if value == target:
            return index
    return -1


def build_input(size):
    return [index * 2 for index in range(size)]


def compute_stats(samples):
    mean = sum(samples) / len(samples)
    variance = sum((sample - mean) ** 2 for sample in samples) / len(samples)
    return {
        "mean": mean,
        "stddev": math.sqrt(variance),
        "min": min(samples),
        "max": max(samples),
    }


def benchmark_size(size):
    values = build_input(size)
    target = values[-1]
    samples = []

    for _ in range(RUNS):
        start_ns = time.perf_counter_ns()
        result = linear_search(values, target)
        end_ns = time.perf_counter_ns()

        if result != size - 1:
            raise RuntimeError(f"Resultado invalido para tamanho {size}: {result}")

        samples.append((end_ns - start_ns) / 1_000_000)

    stats = compute_stats(samples)
    print(f"Python | tamanho={size}")
    for index, sample in enumerate(samples, start=1):
        print(f"  execucao_{index:02d} = {sample:.6f} ms")
    print(f"  media = {stats['mean']:.6f} ms")
    print(f"  desvio = {stats['stddev']:.6f} ms")
    print(f"  minimo = {stats['min']:.6f} ms")
    print(f"  maximo = {stats['max']:.6f} ms")
    print()


def main():
    for size in SIZES:
        benchmark_size(size)


if __name__ == "__main__":
    main()
