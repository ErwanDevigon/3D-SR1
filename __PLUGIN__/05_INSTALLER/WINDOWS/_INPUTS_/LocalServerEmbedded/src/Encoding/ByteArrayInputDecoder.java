/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package Encoding;

import java.io.ByteArrayInputStream;

/**
 * C'est un ByteArrayInputStream qui dechiffrera automatiquement un byte[] crypte passe en parametre
 * @author guyk
 */
public class ByteArrayInputDecoder extends ByteArrayInputStream {
    StreamCipher cipher;

    /**
     * Cree un stream avec le cle par defaut et chiffre les donnees de buf
     * @param buf
     */
    public ByteArrayInputDecoder(byte[] buf) {
        super(buf);

        cipher = new StreamCipher();

        for (int i = 0; i < buf.length; i++) {
            buf[i] = cipher.decodeByte(buf[i]);
        } 
    }
}
