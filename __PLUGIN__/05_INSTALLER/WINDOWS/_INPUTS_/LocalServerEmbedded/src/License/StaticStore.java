/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package License;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.Timer;
import java.util.concurrent.locks.Lock;
import java.util.concurrent.locks.ReentrantLock;
import javax.xml.transform.TransformerConfigurationException;
import javax.xml.transform.TransformerException;

/**
 * Cette classe s'occupe de maintenir une unique instance de LicenStore
 * Elle propose aussi un verrou pour securiser l'acces entre differents threads
 * @author guyk
 */
public class StaticStore {
    private static LicenseStore instance = null;
    private static Lock _lock = new ReentrantLock();
    private static Timer terminator = new Timer();

    /**
     * Verouille l'acces au store
     */
    public static void lock() {
        _lock.lock();
    }

    /**
     * Deverouille l'acces au store
     */
    public static void unlock() {
        _lock.unlock();
    }

    /*Retourne l'instance de licenceStore*/
    public static LicenseStore getInstance() {
        return instance;
    }

    /**
     * Charge le store ou en cree un nouveau si on ne peut pas charger le fichier existant
     * @param path
     */
    public static void LoadLicenseStore(String path) {
        File dbFile = new File(new File(path), "record.db");
        String fileName = dbFile.getPath();

        synchronized (Thread.currentThread()) {
            if (instance == null) {
                try {
                    instance = LicenseStore.load(fileName);
                } catch (FileNotFoundException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new LicenseStore(fileName);
                } catch (TransformerConfigurationException ex) {
                    System.err.println("TransformerConfigurationException");
                } catch (TransformerException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new LicenseStore(fileName);
                } catch (ClassNotFoundException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new LicenseStore(fileName);
                } catch (IOException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new LicenseStore(fileName);
                } catch (ClassCastException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new LicenseStore(fileName);
                }
                catch (NullPointerException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new LicenseStore(fileName);
                }
            }
        }
    }

    /**
     * Ferme le serveur
     * @param delay
     */
    public static void terminate(long delay) {
        terminator.schedule(new Terminator(), delay);
    }
}
