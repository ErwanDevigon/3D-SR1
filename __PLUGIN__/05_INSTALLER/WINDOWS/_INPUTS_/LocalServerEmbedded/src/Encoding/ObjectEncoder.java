package Encoding;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.math.BigInteger;
import java.security.InvalidKeyException;
import java.security.KeyFactory;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.security.PublicKey;
import java.security.spec.InvalidKeySpecException;
import java.security.spec.RSAPublicKeySpec;
import java.util.logging.Level;
import java.util.logging.Logger;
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
     * Retourne la representation en base64 de l'objet Integer passe en parametre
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
     * Crypte une string et retourne sous sa forme Base64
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
     * Crypte un int et le retourne sous la forme Base64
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
     * Prend la forme base64 d'un string crypte en parametre
     * dechiffre cette string et le retourne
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
     * Prend la forme base64 d'un int crypte en parametre
     * Dechiffre ce int et le retourne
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

    private static PublicKey pubkey = getPubKey();

    /**
     * Retourne la cle publique qui est utilisee pour verifier la signature d'un code de licence
     * @return
     */
    public static PublicKey getPubKey() {
        byte[] mod = {0, -67, -61, -66, 82, 70, -64, 4, 118, 42, 96, 61, -86,
        59, -55, 89, 51, -93, -116, 18, 22, 1, 21, 49, -73, 126, -102, 99, 64,
        -69, -22, 44, -44, 38, -64, -57, 62, -126, -48, 50, 36, 60, -9, -99,
        -102, 112, -119, 37, -88, -28, -38, 118, 19, 9, -87, 67, 61, -51, 94,
        69, -37, -19, -17, 66, -118, 110, 62, 98, 118, 47, -100, -105, 126,
        -1, 82, 32, -62, -68, -53, -42, -83, 124, 51, -93, -81, -68, -6, 16,
        113, -44, -70, 63, 66, -69, 64, -52, 111, -14, 40, -13, 73, 34, -102,
        -15, -10, 50, -1, -110, 0, 116, -114, -123, 0, -72, 107, 37, 125,
        -29, -30, 7, -68, -99, 6, -125, -67, -114, 19, 40, 126, 121,
        -113, -6, 106, -52, -13, -54, -15, -59, 4, -108, 100, -109, 49,
        -100, 94, -98, 117, -115, -77, -48, -117, -89, -53, 6, 2, 126,
        -19, 88, 3, 20, -109, 29, -104, -74, -38, -72, -91, 45, 69,
        78, 70, -55, 91, 91, -39, -97, -128, -14, 105, 83, 8, 5, -5, -17,
        -99, -100, 105, 98, 98, -14, -24, 114, 7, -82, -38, 81, -120, -9, 39,
        91, 55, -32, 95, -6, 94, -50, -49, -54, 92, 43, -56, 4, 79, 18, -18, 122,
        56, 40, -84, 118, -94, 21, -97, -5, -51, -115, 7, -25, 61, -127, -127, 64,
        43, 71, -34, 104, -28, 5, -8, 62, 44, -92, 15, -36, 17, -123, -30, -101,
        68, -13, -98, 47, -11, 47, 85, 15, 39};

        byte[] pubexp = {1, 0, 1};

        /*
         * La cle privee, le noit pas etre inclu dans le serveu instalee chez le client
         */
        /*byte[] privexp = {36, 73, 109, -9, 101, -72, 10, 34, 94, 112, 16, -38,
        -96, -100, 28, 6, -105, -37, -115, 9, -48, 35, 49, 98, -103, 63, 4,
        -125, -72, 107, 75, 47, 54, 73, -34, -49, -63, 75, -10, -118, -97,
        109, -22, 33, 66, 43, -73, -101, -40, 71, 62, 20, -35, -32, 20, 15, -103,
        89, -47, -102, 0, -95, -93, -29, -68, -71, 9, 50, -8, 95, -59, 72, 111,
        -94, 80, -55, 108, 56, -66, 80, 102, 83, -87, -107, 77, 89, -76, 19, 80,
        78, 93, 18, 113, -92, 46, 115, -87, -90, -46, -2, -59, 51, 67, -39, -124,
        95, 2, -104, 59, -79, -107, 21, 82, 46, -118, -8, -53, -66, -55, 35, -12,
        18, -18, -42, 44, 120, -43, 97, 37, 45, 57, -19, 49, -4, -24, 111, 49, 85,
        -47, -52, 53, -14, 66, -116, 2, -115, -84, -116, 127, -45, 11, -126, 67,
        -100, -117, -92, -100, 97, -10, 67, 59, -23, 115, 24, -104, 3, -24, 125, 98,
        -6, 45, 31, 98, 18, -88, -35, -62, 29, 73, 86, 110, 40, -19, -70, 91, -35, 112,
        -104, 66, -13, -76, 115, 86, -69, -122, 10, -36, -66, -118, -47, -110, 39, 77, 42,
        -33, 31, 108, 124, -69, -15, 50, 126, 79, -112, 106, 99, -114, -23, -96, -51, 118,
        -104, 17, -48, 124, -119, 19, 88, 122, -108, 112, 99, -46, -119, -17,
        -37, 101, -119, -57, 79, 28, 44, 3, 53, -57, 32, -60, 111, -128, -69,
        34, -115, 13, -124, 77, 65};*/

        RSAPublicKeySpec keySpec = new RSAPublicKeySpec(new BigInteger(mod), new BigInteger(pubexp));
        KeyFactory fact;
        PublicKey pubKey= null;
        try {
            fact = KeyFactory.getInstance("RSA");
            pubKey = fact.generatePublic(keySpec);
        } catch (InvalidKeySpecException ex) {
            Logger.getLogger(ObjectEncoder.class.getName()).log(Level.SEVERE, null, ex);
        } catch (NoSuchAlgorithmException ex) {
            Logger.getLogger(ObjectEncoder.class.getName()).log(Level.SEVERE, null, ex);
        }

        return pubKey;
    }

    /**
     * Est utilise pour dechiffrer la signature du code de licence
     * Dechiffre data avec la cle pubkey
     * @param data
     * @return
     */
    public static byte[] rsaUnsign(byte[] data) {
        try {
            Cipher cipher = Cipher.getInstance("RSA");
            cipher.init(Cipher.DECRYPT_MODE, pubkey);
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
}
