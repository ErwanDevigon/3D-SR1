/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package Encoding;

import java.io.ByteArrayOutputStream;

/**
 * ByteArrayInputStream qui dechiffrera les donnees qui sont lus
 * @author guyk
 */
public class ByteArrayOutputEncoder extends ByteArrayOutputStream {
    StreamCipher cipher;
    
    /**
     * Cree un stream qu iutilise la clee par defaut
     */
    public ByteArrayOutputEncoder() {
        cipher = new StreamCipher();
    }
    
    @Override
    public void write(int b) {
        super.write(cipher.encodeByte((byte)b));
    }

    @Override
    public void write(byte[] b, int off, int len) {
        for (int i = 0; i < len; i++) {
            b[off + i] = cipher.encodeByte(b[off + i]);
        }

        super.write(b, off, len);
    }
}
