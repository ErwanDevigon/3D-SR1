/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package License;

import java.util.List;

/**
 * Cette classe sert d'interface entre l'interface web et le coeur du server
 * Elle etait utile du temps ou on utilisait une jsp pour masquer un peu le fonctionnement interne du serveur
 * @author guyk
 */
public class UiProxy {
    /**
     * Verouille l'acces a LicenseStore
     */
    public void lock() {
        StaticStore.lock();
    }

    /**
     * Deverouille l'acces a LicenseStore
     */
    public void unlock() {
        StaticStore.unlock();
    }

    /**
     * Retourne True si il  ya un code de licence actif
     * @return
     */
    public boolean isLicenseActive() {
        return StaticStore.getInstance().isLicenseActive();
    }

    /**
     * Retourne true si la licence n'est plus valide
     * @return
     */
    public boolean isExpired() {
        return StaticStore.getInstance().isExpired();
    }

    /**
     * Retourne le nombre de licence actives
     * @return
     */
    public int getNumberOfLicense() {
        return StaticStore.getInstance().licenses.size();
    }

    /**
     * Retourne la date d'expiration en format texte
     * @return
     */
    public String getExpiryDate() {
        return StaticStore.getInstance().getExpiryDate();
    }

    /**
     * Affecte un nouveau code de licence au serveur
     * @param code
     * @throws InvalidCodeException
     * @throws InvalidMacException
     * @throws InvalidExpException
     * @throws InvalidGenException
     * @throws ValidCodeException
     */
    public void setLicenseCode(String code) throws InvalidCodeException, InvalidMacException, InvalidExpException, InvalidGenException, ValidCodeException {
        StaticStore.getInstance().setLicenseCode(code);
    }

    /**
     * Retourne la forme textuelle de l'adresse mac de la machine
     * @return
     */
    public String getMacAddress() {
        return LicenseStore.getMacAddress();
    }

    /**
     * Retourne une liste de LicenseRecord
     * @return
     */
    public List<LicenseRecord> getLicenseList() {
        return StaticStore.getInstance().getLicenseList();
    }

    /**
     * Ferme le serveur
     * @param delay
     */
    public static void terminate(long delay) {
        StaticStore.terminate(delay);
    }
}
