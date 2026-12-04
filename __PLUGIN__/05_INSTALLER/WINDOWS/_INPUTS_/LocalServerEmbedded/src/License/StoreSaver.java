package License;

import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.logging.Level;
import java.util.logging.Logger;
import javax.xml.parsers.ParserConfigurationException;
import javax.xml.transform.TransformerConfigurationException;
import javax.xml.transform.TransformerException;

/**
 * Thread qui sauvegarde LicenStore quand il a recu un signal de sauvegarde, n'est plus tres utile
 * car on ne sauvegarde plus a chaque demadne de licence, et il y a donc moins de probleme de performances
 * @author guyk
 */
public class StoreSaver extends Thread {
    /**
     * Permet de faire un sauvegarde lorsque triggersave est appele pour al premiere fois
     */
    protected boolean firstRun;

    /**
     * Creator
     */
    public StoreSaver() {
        this.firstRun = true;
    }

    /**
     * Attend qu'un autre thread lui demande de faire un sauvegarde
     */
    protected void waitForTrigger() {
        System.out.println("Gonna wait");

        synchronized (this) {

            try {
                wait();
            } catch (InterruptedException ex) {
                Logger.getLogger(StoreSaver.class.getName()).log(Level.SEVERE, null, ex);
            }
        }

        System.out.println("Wait done");
    }

    /**
     * Boucle princpale du thread
     */
    @Override
    public void run() {
        while (true) {
            if (!firstRun) {
                waitForTrigger();
            } else {
                firstRun = false;
            }

            StaticStore.lock();
            try {
                StaticStore.getInstance().save();
                System.out.println("Save done");
            } catch (FileNotFoundException ex) {
                System.err.println("Could not save the file");
            } catch (ParserConfigurationException ex) {
                System.err.println("Could not save the file");
            } catch (TransformerConfigurationException ex) {
                System.err.println("Could not save the file");
            } catch (TransformerException ex) {
                System.err.println("Could not save the file");
            } catch (IOException e) {
                System.err.println("Could not save the file");
            } catch (Exception e) {
                System.err.println("Could not save the file");
            } finally {
                StaticStore.unlock();
            }
        }
    }
}
