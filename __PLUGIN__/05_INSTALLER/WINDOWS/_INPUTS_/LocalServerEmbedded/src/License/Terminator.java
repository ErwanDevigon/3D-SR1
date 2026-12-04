/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package License;

import java.util.TimerTask;

/**
 * Cette classe sert a fermer le serveur au bout d'un certain temps
 * Elle sert quand l'utilisateur click sur le lien shutdown pour avoir le temsp d'afficher une page web avant
 * @author guyk
 */
public class Terminator extends TimerTask {

    @Override
    public void run() {
        System.exit(0);
    }

}
