import java.util.Random;
import java.lang.Thread;
import java.lang.Runnable;
public class Producteur implements Runnable {
    private String tab[];
    BoiteMsg boite;
    Thread thread;

    public void remplir(){
        String caracteres = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
        Random random = new Random();

        int longueur = tab.length;

        for (int i = 0; i < longueur - 1; i++) {
            int index = random.nextInt(caracteres.length());
            tab[i] = caracteres.charAt(index) + "";
        }
        tab[longueur - 1] = "termine";
    }

    public Producteur(BoiteMsg boite, int taille) {
        this.thread = new Thread();
        this.boite = boite;
        this.tab = new String[taille];
        remplir();
    }



    public void produire() {
        for(int i = 0; i < tab.length; i++) {
            try {
                Thread.sleep(2000);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
            boite.deposer(tab[i]);
            // System.out.println("Producteur "+Thread.currentThread().threadId() + " a déposé: " + tab[i]);
        }
    }

    @Override
    public void run() {
        produire();
    }
}