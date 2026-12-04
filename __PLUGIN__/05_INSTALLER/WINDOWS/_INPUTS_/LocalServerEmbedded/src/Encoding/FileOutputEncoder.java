package Encoding;

import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;

/**
 * Cette classe permet de chiffrer le fichier qui va etre ecrit
 * elle est utiliser pour crypter record.db qui contient les infos sur la licence
 * @author guyk
 */
public class FileOutputEncoder extends FileOutputStream {

    StreamCipher cipher;

    /**
     * Cree un stream
     * @param name
     * @throws FileNotFoundException
     */
    public FileOutputEncoder(String name) throws FileNotFoundException {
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
    public void write(int b) throws IOException {
        super.write(cipher.encodeByte((byte)b));
    }

    @Override
    public void write(byte[] b, int off, int len) throws IOException {
        for (int i = 0; i < len; i++) {
            b[off + i] = cipher.encodeByte(b[off + i]);
        }

        super.write(b, off, len);
    }


}
