/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package Encoding;

import java.io.ByteArrayInputStream;

/**
 * ByteArrayInputStream qui chiffrera les donnees que on lui passera en entree
 * @author guyk
 */
public class ByteArrayInputDecoder extends ByteArrayInputStream {
    StreamCipher cipher;

    /**
     * Cree un stream qui utilise la clee par defaut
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
