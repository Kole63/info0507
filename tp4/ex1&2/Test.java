// public class Test {
//     public static void main(String[] args) {
//         int numberOfThreads = 5;
//         for (int i = 1; i <= numberOfThreads; i++) {
//             Runnable task = new Runnable() {
//                 @Override
//                 public void run() {
//                     // Simulate some work with a sleep
//                     try {
//                         Thread.sleep(1000);
//                     } catch (InterruptedException e) {
//                         e.printStackTrace();
//                     }
//                 }
//             };
//             HwThread thread = new HwThread(task, i);
//             thread.start();
//         }
//     }
// }
// public class Test {
//     static int numberOfThreads = 8;
//     public static void main(String[] args) {
//         for (int i = 1; i <= numberOfThreads; i++) {
//             Runnable task = new Runnable() {
//                 @Override
//                 public void run() {
//                     // Simulate some work with a sleep
//                     try {
//                         Thread.sleep(1000);
//                     } catch (InterruptedException e) {
//                         e.printStackTrace();
//                     }
//                 }
//             };
//             HwThread thread = new HwThread(task, i,numberOfThreads);
//             thread.run();
//         }
//     }
// }
public class Test {
    static int numberOfThreads = 8;
    public static void main(String[] args) {
        for (int i = 1; i <= numberOfThreads; i++) {
            Thread a;
            a = new Thread(new HwThread(i,numberOfThreads));
            a.start();
        }
    }
}