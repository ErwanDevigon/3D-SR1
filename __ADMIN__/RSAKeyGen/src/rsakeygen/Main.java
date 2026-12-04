package rsakeygen;

import java.security.KeyFactory;
import java.security.KeyPair;
import java.security.KeyPairGenerator;
import java.security.NoSuchAlgorithmException;
import java.security.SecureRandom;
import java.security.spec.InvalidKeySpecException;
import java.security.spec.RSAPrivateKeySpec;
import java.security.spec.RSAPublicKeySpec;
import java.util.Calendar;

/**
 * Ce programme sert a generer une pair de cle RSA qu iseront utiliser pour verifier la signature du code de licence
 * @author guyk
 */
public class Main {


    /**
     * Genere la nouvelle pair de cle RSA
     * @return
     * @throws NoSuchAlgorithmException
     * @throws InterruptedException
     */
    public static KeyPair genRSAKey() throws NoSuchAlgorithmException, InterruptedException {
        KeyPairGenerator kpg = KeyPairGenerator.getInstance("RSA");
        SecureRandom ran = new SecureRandom();

        Calendar now;

        /*
         * Initialize le generateur de nombre aleatoire
         */
        for (byte b = 0; b < 10; b++) {
            now = Calendar.getInstance();

            ran.setSeed(now.get(Calendar.MILLISECOND));
            ran.setSeed(now.get(Calendar.SECOND));
            ran.setSeed(now.get(Calendar.MINUTE));
            ran.setSeed(now.get(Calendar.HOUR));
            ran.setSeed(now.get(Calendar.DAY_OF_WEEK));
            ran.setSeed(now.get(Calendar.DAY_OF_MONTH));
            ran.setSeed(now.get(Calendar.DAY_OF_YEAR));
            ran.setSeed(now.get(Calendar.MONTH));
            ran.setSeed(now.get(Calendar.YEAR));

            Thread.sleep(now.get(Calendar.MILLISECOND));
        }

        /*
         * Genere un clee 2048 bits
         */
        kpg.initialize(2048, ran);
        kpg.generateKeyPair();
        return kpg.genKeyPair();
    }

    /**
     * @param args the command line arguments
     * @throws InvalidKeySpecException
     * @throws NoSuchAlgorithmException
     * @throws InterruptedException
     */
    public static void main(String[] args) throws InvalidKeySpecException, NoSuchAlgorithmException, InterruptedException {
        KeyPair pair = genRSAKey();
        KeyFactory fact = KeyFactory.getInstance("RSA");

        RSAPublicKeySpec pub = fact.getKeySpec(pair.getPublic(), RSAPublicKeySpec.class);
        RSAPrivateKeySpec priv = fact.getKeySpec(pair.getPrivate(), RSAPrivateKeySpec.class);

        byte[] array;

        /*
         * Format les differentes parties pour les imprimer dans la console
         */

        System.out.println("Modulus");
        System.out.print("{");

        array = pub.getModulus().toByteArray();

        for (int i = 0; i < array.length; i++) {
            System.out.print(array[i]);
            if (i != array.length - 1) {
                System.out.print(", ");
            }
        }

        System.out.println("}");

        System.out.println("Pub Exp");
        System.out.print("{");

        array = pub.getPublicExponent().toByteArray();

        for (int i = 0; i < array.length; i++) {
            System.out.print(array[i]);
            if (i != array.length - 1) {
                System.out.print(", ");
            }
        }

        System.out.println("}");

        System.out.println("Priv Exp");
        System.out.print("{");

        array = priv.getPrivateExponent().toByteArray();

        for (int i = 0; i < array.length; i++) {
            System.out.print(array[i]);
            if (i != array.length - 1) {
                System.out.print(", ");
            }
        }

        System.out.println("}");
    }
}
