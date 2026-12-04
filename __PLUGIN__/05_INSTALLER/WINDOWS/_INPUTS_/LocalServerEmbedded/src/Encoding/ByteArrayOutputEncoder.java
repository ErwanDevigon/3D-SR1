/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package Encoding;

import java.io.ByteArrayOutputStream;

/**
 * C'est un ByteArrayOutputStream qui chiffera les octets que l'o necrit dedans
 * @author guyk
 */
public class ByteArrayOutputEncoder extends ByteArrayOutputStream {
    StreamCipher cipher;
    
    /**
     * Creer un nouveau stream avec une cle par defaut
     */
    public ByteArrayOutputEncoder() {
        cipher = new StreamCipher();
    }
    
    /**
     * Surcharge des methodes pour chiffrer les donnes au fur et a mesure que on les ecrit dans le stream
     * @param b
     */
    @Override
    public void write(int b) {
        super.write(cipher.encodeByte((byte)b));
    }

    /**
     * Surcharge des methodes pour chiffrer les donnes au fur et a mesure que on les ecrit dans le stream
     * @param b
     * @param off
     * @param len
     */
    @Override
    public void write(byte[] b, int off, int len) {
        for (int i = 0; i < len; i++) {
            b[off + i] = cipher.encodeByte(b[off + i]);
        }

        super.write(b, off, len);
    }
}
