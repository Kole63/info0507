
import java.util.concurrent.ArrayBlockingQueue;

public class BoiteMsg {
    ArrayBlockingQueue<String> queue;

    public BoiteMsg(int taille) {
        this.queue = new ArrayBlockingQueue<>(taille);
    }

    public void deposer(String msg) {
        try {
            queue.put(msg);

            System.out.println("Message depose par le producteur "
                + Thread.currentThread().threadId()
                + ": " + msg
                + " - " + queue.remainingCapacity()
                + " places restantes dans la file");

        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }

    public String recuperer() {
        try {
            String msg = queue.take();

            System.out.println("Message recu par le consommateur "
                + Thread.currentThread().threadId()
                + ": " + msg
                + " - " + queue.remainingCapacity()
                + " places restantes dans la file");

            return msg;

        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
            return null;
        }
    }
}
