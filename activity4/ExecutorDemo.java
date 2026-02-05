
import java.util.concurrent.*;
import java.util.stream.IntStream;

public class ExecutorDemo {

    static class Task implements Runnable {
        private final int id;

        Task(int id) {
            this.id = id;
        }

        @Override
        public void run() {
            System.out.println(
                "Task " + id + " running on " + Thread.currentThread().getName()
            );
            try {
                Thread.sleep(5000); // keep threads alive
            } catch (InterruptedException e) {}
        }
    }

    public static void main(String[] args) throws Exception {

        // 1 Single Thread Executor
        ExecutorService single = Executors.newSingleThreadExecutor();
        for (int i = 1; i <= 3; i++)
            single.execute(new Task(i));
        single.shutdown();

        // 2 Cached Thread Pool
        ExecutorService cached = Executors.newCachedThreadPool();
        for (int i = 4; i <= 8; i++)
            cached.execute(new Task(i));
        cached.shutdown();

        // 3️ Fork-Join Parallelism
        try (ForkJoinPool forkJoinPool = new ForkJoinPool()) {
            forkJoinPool.submit(() ->
                IntStream.range(9, 14).parallel().forEach(i -> {
                    System.out.println(
                        "ForkJoin Task " + i +
                        " running on " + Thread.currentThread().getName()
                    );
                    try { Thread.sleep(5000); } catch (Exception e) {}
                })
            ).get();
        }
    }
}

