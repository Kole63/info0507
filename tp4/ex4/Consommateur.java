import java.lang.Thread;
import java.lang.Runnable;
public class Consommateur implements Runnable {
    BoiteMsg boite;
    Thread thread;

    public Consommateur(BoiteMsg boite) {
        this.boite = boite;
        this.thread = new Thread();
    }

    @Override
    public void run() {
        consommer();
    }

    public void consommer() {
        String msg;
        do {
            msg = boite.recuperer();
            // System.out.println("Consommateur " + Thread.currentThread().getId() + " a récupéré: " + msg);
            try {
                Thread.sleep(2000);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        } while (!msg.equals("termine"));
        if (msg.equals("termine")) {
            //Message recu par le consommateur 19: Termine - 5 places restantes dans la file
            System.out.println("Consommateur " + Thread.currentThread().threadId() + " a terminé la consommation.");
        }
    }
}