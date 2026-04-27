import java.util.Locale;

public class LinearSearchBenchmark {
    private static final int RUNS = 10;
    private static final int[] SIZES = {100, 1000, 10000};

    public static int linearSearch(int[] values, int target) {
        for (int i = 0; i < values.length; i++) {
            if (values[i] == target) {
                return i;
            }
        }
        return -1;
    }

    public static int[] buildInput(int size) {
        int[] values = new int[size];
        for (int i = 0; i < size; i++) {
            values[i] = i * 2;
        }
        return values;
    }

    public static double mean(double[] samples) {
        double sum = 0.0;
        for (double sample : samples) {
            sum += sample;
        }
        return sum / samples.length;
    }

    public static double stddev(double[] samples, double mean) {
        double variance = 0.0;
        for (double sample : samples) {
            double delta = sample - mean;
            variance += delta * delta;
        }
        return Math.sqrt(variance / samples.length);
    }

    public static double min(double[] samples) {
        double result = samples[0];
        for (double sample : samples) {
            if (sample < result) {
                result = sample;
            }
        }
        return result;
    }

    public static double max(double[] samples) {
        double result = samples[0];
        for (double sample : samples) {
            if (sample > result) {
                result = sample;
            }
        }
        return result;
    }

    public static void benchmarkSize(int size) {
        int[] values = buildInput(size);
        int target = values[size - 1];
        double[] samples = new double[RUNS];

        for (int run = 0; run < RUNS; run++) {
            long start = System.nanoTime();
            int result = linearSearch(values, target);
            long end = System.nanoTime();

            if (result != size - 1) {
                throw new IllegalStateException("Resultado invalido para tamanho " + size);
            }

            samples[run] = (end - start) / 1_000_000.0;
        }

        double avg = mean(samples);
        System.out.println("Java | tamanho=" + size);
        for (int run = 0; run < RUNS; run++) {
            System.out.printf(Locale.US, "  execucao_%02d = %.6f ms%n", run + 1, samples[run]);
        }
        System.out.printf(Locale.US, "  media = %.6f ms%n", avg);
        System.out.printf(Locale.US, "  desvio = %.6f ms%n", stddev(samples, avg));
        System.out.printf(Locale.US, "  minimo = %.6f ms%n", min(samples));
        System.out.printf(Locale.US, "  maximo = %.6f ms%n%n", max(samples));
    }

    public static void main(String[] args) {
        for (int size : SIZES) {
            benchmarkSize(size);
        }
    }
}
