import java.lang.Thread;
import java.lang.Runnable;
// public class HwThread extends Thread {
//     private int threadNumber;

//     public HwThread(Runnable task, int threadNumber) {
//         super(task);
//         this.threadNumber = threadNumber;
//     }

//     @Override
//     public void run() {
//         System.out.println("Thread " + threadNumber + " is starting.");
//         super.run();
//     }
// }
// public class HwThread implements Runnable {
//     private Thread thread;
//     private int threadNumber;
//     private int numberOfThreads;

//     public HwThread(Runnable task, int threadNumber, int numberOfThreads) {
//         this.thread = new Thread(task);
//         this.threadNumber = threadNumber;
//         this.numberOfThreads = numberOfThreads;
//     }

//     public void run() {
//         System.out.println("Bonjour le monde du thread "+threadNumber+"/"+numberOfThreads+", d'id "+thread.threadId()+" et de nom "+thread.getName());
//         thread.start();
//     }
// }

public class HwThread implements Runnable {
    private Thread thread;
    private int threadNumber;
    private int numberOfThreads;

    public HwThread(int threadNumber, int numberOfThreads) {
        this.thread = new Thread();
        this.threadNumber = threadNumber;
        this.numberOfThreads = numberOfThreads;
    }

    public void run() {
        System.out.println("Bonjour le monde du thread "+threadNumber+"/"+numberOfThreads+", d'id "+thread.threadId()+" et de nom "+thread.getName());
        thread.start();
    }
}