package Encoding;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.security.InvalidKeyException;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.security.PrivateKey;
import javax.crypto.BadPaddingException;
import javax.crypto.Cipher;
import javax.crypto.IllegalBlockSizeException;
import javax.crypto.NoSuchPaddingException;

/**
 * Cette classe permet de retourner une cle associe a un id
 * @author guyk
 */
public class ObjectEncoder {

    /**
     * Retourne le hash SHA1 d'un tableau de byte
     * @param b 
     * @return
     * @throws IOException
     */
    public static byte[] hashBytes(byte[] b) throws IOException {
        MessageDigest md = null;
        try {
            md = MessageDigest.getInstance("SHA-1");
        } catch (NoSuchAlgorithmException ex) {
            System.err.println("No SHA-1 found");
        }

        if (md != null) {
            md.update(b);
            return md.digest();
        } else {
            return b;
        }
    }

    /**
     * Retourne le hash SHA1 d'une chaine
     * @param s
     * @return
     * @throws IOException
     */
    public static byte[] hashString(String s) throws IOException {
        ByteArrayOutputStream array = new ByteArrayOutputEncoder();
        ObjectOutputStream obj = new ObjectOutputStream(array);

        obj.writeUTF(s);
        obj.flush();

        return hashBytes(array.toByteArray());
    }

    /**
     * Retourne la representation en base64 de l'objet passe en parametre
     * Utilise de la serialization
     * @param o
     * @return
     * @throws IOException
     */
    public static String toBase64(Object o) throws IOException {
        ByteArrayOutputStream array = new ByteArrayOutputEncoder();
        ObjectOutputStream obj = new ObjectOutputStream(array);

        obj.writeObject(o);
        obj.flush();

        String result = Base64.encodeBytes(array.toByteArray());

        return result;
    }

    /**
     *
     * @param s
     * @return
     * @throws IOException
     */
    public static String encodeString(String s) throws IOException {
        ByteArrayOutputStream array = new ByteArrayOutputEncoder();
        ObjectOutputStream obj = new ObjectOutputStream(array);

        obj.writeUTF(s);
        obj.flush();

        String result = Base64.encodeBytes(array.toByteArray());

        return result;
    }

    /**
     *
     * @param i
     * @return
     * @throws IOException
     */
    public static byte[] encodeInt(int i) throws IOException {
        ByteArrayOutputStream array = new ByteArrayOutputEncoder();
        ObjectOutputStream obj = new ObjectOutputStream(array);

        obj.writeInt(i);
        obj.flush();

        return array.toByteArray();
    }


    /**
     * Retourne l'integer represente par le code en base64 passe en parametre
     * @param s
     * @return
     * @throws IOException
     * @throws ClassNotFoundException
     */
    public static Object fromBase64(String s) throws IOException, ClassNotFoundException {
        ByteArrayInputStream array = null;
        try {
            array = new ByteArrayInputDecoder(Base64.decode(s));
        } catch (java.lang.IllegalArgumentException e) {
            return null;
        }

        ObjectInputStream obj = new ObjectInputStream(array);

        return obj.readObject();
    }

    /**
     * Prend un parametre la forme base64 est retourne le string qui etait crypte
     * @param s
     * @return
     * @throws IOException
     * @throws ClassNotFoundException
     */
    public static String decodeString(String s) throws IOException, ClassNotFoundException {
        ByteArrayInputStream array = null;
        try {
            array = new ByteArrayInputDecoder(Base64.decode(s));
        } catch (java.lang.IllegalArgumentException e) {
            return null;
        }

        ObjectInputStream obj = new ObjectInputStream(array);

        return obj.readUTF();
    }

    /**
     *
     * @param b
     * @return
     * @throws IOException
     * @throws ClassNotFoundException
     */
    public static int decodeInt(byte[] b) throws IOException, ClassNotFoundException {
        ByteArrayInputStream array = null;
        try {
            array = new ByteArrayInputDecoder(b);
        } catch (java.lang.IllegalArgumentException e) {
            return 0;
        }

        ObjectInputStream obj = new ObjectInputStream(array);

        return obj.readInt();
    }

    private static PrivateKey privkey = getPrivKey();

    /**
     * Retourne la cle RSA qu iest utiliser pour signer le hash du code de licence
     * @return
     */
    public static PrivateKey getPrivKey() {
        /* RSA private exponent [redacted] — omitted from this published archive. */
        return null;
    }

    /**
     *
     * @param data
     * @return
     */
    public static byte[] rsaSign(byte[] data) {
        try {
            Cipher cipher = Cipher.getInstance("RSA");
            cipher.init(Cipher.ENCRYPT_MODE, privkey);
            return cipher.doFinal(data);
        } catch (IllegalBlockSizeException ex) {
            System.err.println("IllegalBlockSizeException");
        } catch (BadPaddingException ex) {
            System.err.println("BadPaddingException");
        } catch (InvalidKeyException ex) {
            System.err.println("Invalid RSA key");
        } catch (NoSuchAlgorithmException ex) {
            System.err.println("No RSA found");
        } catch (NoSuchPaddingException ex) {
            System.err.println("NoSuchPaddingException");
        }

        return null;
    }

    /**
     *
     */
    public ObjectEncoder() {
    }
}
