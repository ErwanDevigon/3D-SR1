package License;

import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.logging.Level;
import java.util.logging.Logger;
import javax.xml.parsers.ParserConfigurationException;
import javax.xml.transform.TransformerConfigurationException;
import javax.xml.transform.TransformerException;

/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
/**
 *
 * @author guyk
 */
public class StoreSaver extends Thread {
    /**
     * Permet de faireune sauvegarde au premeir appel de trigger save
     */
    protected boolean firstRun;

    /**
     * Creator
     */
    public StoreSaver() {
        this.firstRun = true;
    }

    /**
     * Attend une demadne de sauvegarde la part de customer store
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
            }
            finally {
                StaticStore.unlock();
            }
        }
    }
}
