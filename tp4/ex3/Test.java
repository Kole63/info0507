import java.lang.Thread;
import java.lang.Runnable;

public class Test {
    public static void main(String[] args) {
        BoiteMsg boite = new BoiteMsg();
        Producteur producteur = new Producteur(boite, 10);
        Consommateur consommateur = new Consommateur(boite);

        Thread threadProducteur = new Thread(producteur);
        Thread threadConsommateur = new Thread(consommateur);

        threadProducteur.start();
        threadConsommateur.start();
    }
}