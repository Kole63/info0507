
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

public class Test {
    public static void main(String[] args) {

        BoiteMsg boite = new BoiteMsg(5);

        // Création des 4 producteurs
        Producteur producteur = new Producteur(boite, 10);
        Producteur producteur2 = new Producteur(boite, 10);
        Producteur producteur3 = new Producteur(boite, 10);
        Producteur producteur4 = new Producteur(boite, 10);

        // Création des 4 consommateurs
        Consommateur consommateur = new Consommateur(boite);
        Consommateur consommateur2 = new Consommateur(boite);
        Consommateur consommateur3 = new Consommateur(boite);
        Consommateur consommateur4 = new Consommateur(boite);

        // Création d'un pool de 8 threads
        ExecutorService executeur = Executors.newFixedThreadPool(8);

        // Exécution des 4 producteurs
        executeur.execute(producteur);
        executeur.execute(producteur2);
        executeur.execute(producteur3);
        executeur.execute(producteur4);

        // Exécution des 4 consommateurs
        executeur.execute(consommateur);
        executeur.execute(consommateur2);
        executeur.execute(consommateur3);
        executeur.execute(consommateur4);

        // Arrêt de l'exécuteur après les tâches soumises
        executeur.shutdown();
    }
}
