public class BoiteMsg {
    String msg;
    int etat; // 0: vide, 1: plein

    public BoiteMsg() {
        this.msg = "";
        this.etat = 0;
    }
    public synchronized void deposer(String msg) {
        while (etat == 1) {
            try {
                wait();
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        this.msg = msg;
        etat = 1;
        notifyAll();
    }

    public synchronized String recuperer() {
        while (etat == 0) {
            try {
                wait();
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        String msgRetire = this.msg;
        this.msg = "";
        etat = 0;
        notifyAll();
        return msgRetire;
    }
}