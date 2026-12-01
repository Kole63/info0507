import java.lang.Thread;
import java.lang.Runnable;

public class Test {
    public static void main(String[] args) {
        //Message recu par le consommateur 15: Le - 5 places restantes dans la file
        // Message recu par le consommateur 19: Le - 5 places restantes dans la file
        // Message depose par le producteur 18: Le - 4 places restantes dans la file
        // Message depose par le producteur 14: Le - 4 places restantes dans la file
        BoiteMsg boite = new BoiteMsg(5);
        Producteur producteur = new Producteur(boite, 10);
        Producteur producteur2 = new Producteur(boite, 10);
        Producteur producteur3 = new Producteur(boite, 10);
        Producteur producteur4 = new Producteur(boite, 10);
        Consommateur consommateur = new Consommateur(boite);
        Consommateur consommateur2 = new Consommateur(boite);
        Consommateur consommateur3 = new Consommateur(boite);
        Consommateur consommateur4 = new Consommateur(boite);
        Thread threadProducteur = new Thread(producteur);
        Thread threadProducteur2 = new Thread(producteur2);
        Thread threadProducteur3 = new Thread(producteur3);
        Thread threadProducteur4 = new Thread(producteur4);
        Thread threadConsommateur = new Thread(consommateur);
        Thread threadConsommateur2 = new Thread(consommateur2);
        Thread threadConsommateur3 = new Thread(consommateur3);
        Thread threadConsommateur4 = new Thread(consommateur4);

        threadProducteur.start();
        threadProducteur2.start();
        threadProducteur3.start();
        threadProducteur4.start();
        threadConsommateur.start();
        threadConsommateur2.start();
        threadConsommateur3.start();
        threadConsommateur4.start();


    }
}