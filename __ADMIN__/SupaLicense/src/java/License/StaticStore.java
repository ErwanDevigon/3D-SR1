/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package License;

import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.concurrent.locks.Lock;
import java.util.concurrent.locks.ReentrantLock;
import javax.xml.transform.TransformerConfigurationException;
import javax.xml.transform.TransformerException;

/**
 *
 * @author guyk
 */
public class StaticStore {
    private static CustomerStore instance = null;
    private static Lock _lock = new ReentrantLock();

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

    /**
     * Retourne l'instance du LicenseStore
     * @return
     */
    public static CustomerStore getInstance() {
        return instance;
    }

    /**
     * Charge LicenseStore our retourne une nouvelle isntance si on a pas pu charger le fichier
     */
    public static void LoadCustomerStore() {
        String fileName = "data.db";

        synchronized (Thread.currentThread()) {
            if (instance == null) {
                try {
                    instance = CustomerStore.load(fileName);
                } catch (FileNotFoundException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new CustomerStore(fileName);
                } catch (TransformerConfigurationException ex) {
                    System.err.println("TransformerConfigurationException");
                } catch (TransformerException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new CustomerStore(fileName);
                } catch (ClassNotFoundException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new CustomerStore(fileName);
                } catch (IOException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new CustomerStore(fileName);
                } catch (ClassCastException ex) {
                    System.out.println(fileName + " not found, creating new file");
                    instance = new CustomerStore(fileName);
                }
            }
        }
    }
}
