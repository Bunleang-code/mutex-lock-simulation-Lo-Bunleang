public class Main {

    public static void main(String[] args) throws InterruptedException {

        Bank bank = new Bank();

        /* =========================
           TEST BEFORE LOCK
           ========================= */
        System.out.println("===== BEFORE LOCK =====");

        Thread t1 = new Thread(bank::runWithoutLock, "Thread1");
        Thread t2 = new Thread(bank::runWithoutLock, "Thread2");
        Thread t3 = new Thread(bank::runWithoutLock, "Thread3");

        t1.start();
        t2.start();
        t3.start();

        t1.join();
        t2.join();
        t3.join();

        /* Reset shared resource */
        Bank.resetBalance();

        System.out.println("\n===== AFTER LOCK =====");

        /* =========================
           TEST AFTER LOCK
           ========================= */
        Thread t4 = new Thread(bank::runWithLock, "Thread1");
        Thread t5 = new Thread(bank::runWithLock, "Thread2");
        Thread t6 = new Thread(bank::runWithLock, "Thread3");

        t4.start();
        t5.start();
        t6.start();

        t4.join();
        t5.join();
        t6.join();
    }
}
