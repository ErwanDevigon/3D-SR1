/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package Encoding;

import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;

/**
 * Cette classe permet de decoder un fichier chiffre,
 * elle est utiliser pour crypter record.db qui contient les infos sur la licence
 * @author guyk
 */
public class FileInputDecoder extends FileInputStream {
    StreamCipher cipher;

    /**
     * Cree un nouveau stream
     * @param name
     * @throws FileNotFoundException
     */
    public FileInputDecoder(String name) throws FileNotFoundException {
        super(name);

        /*Cle utilise pour crypter le fichier qui contient les info de licence*/
        int[] state = new int[StreamCipher.keySize];
        state[0] = 0x5a54d5ae;
        state[1] = 0xd41236cb;
        state[2] = 0x9832bced;
        state[3] = 0x562440de;

        cipher = new StreamCipher(state);
    }

    @Override
    public int read() throws IOException {
        int result = super.read();

        if (result > 0) {
            result = cipher.decodeByte((byte)result);
        }

        return result;
    }

    @Override
    public int read(byte[] b, int off, int len) throws IOException {
        int result = super.read(b, off, len);

        if (result > 0) {
            for (int i = 0; i < result; i++) {
                b[off + i] = cipher.decodeByte(b[off + i]);
            }
        }

        return result;
    }
}
