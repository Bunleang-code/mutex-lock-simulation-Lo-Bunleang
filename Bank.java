public class Bank {

    // Shared resource
    private static int balance = 0;

    // Lock object (used only in AFTER lock)
    private static final Object lock = new Object();

    /* =========================
       BEFORE LOCK (NO SYNC)
       ========================= */
    public void runWithoutLock() {
        deposit();
        System.out.println(
            "[NO LOCK] After deposit "
            + Thread.currentThread().getName() + " " + balance
        );

        withdraw();
        System.out.println(
            "[NO LOCK] After withdraw "
            + Thread.currentThread().getName() + " " + balance
        );
    }

    /* =========================
       AFTER LOCK (WITH SYNC)
       ========================= */
    public void runWithLock() {
        synchronized (lock) {
            deposit();
            System.out.println(
                "[WITH LOCK] After deposit "
                + Thread.currentThread().getName() + " " + balance
            );

            withdraw();
            System.out.println(
                "[WITH LOCK] After withdraw "
                + Thread.currentThread().getName() + " " + balance
            );
        }
    }

    /* ===== Common methods ===== */
    private void deposit() {
        balance += 100;
    }

    private void withdraw() {
        balance -= 100;
    }

    public static void resetBalance() {
        balance = 0;
    }
}
