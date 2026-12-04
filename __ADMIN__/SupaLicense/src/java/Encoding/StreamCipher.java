package Encoding;

/**
 * Permet de chiffrer un flux d'octets
 * @author guyk
 */
public class StreamCipher {

    /**
     * taille de la clee
     */
    protected final static int keySize = 4;
    /**
     * state est l'etat actuel dans lequel se trouve le generateur
     */
    protected int[] state;

    /**
     * retourne l'identifiant du bloc suivant
     * @param i
     * @return
     */
    protected int getNextBlock(int i) {
        i++;

        if (i == keySize) {
            i = 0;
        }

        return i;
    }

    /**
     * retourne l'identifiant du bloc precedent
     * @param i
     * @return
     */
    protected int getPrevBlock(int i) {
        if (i == 0) {
            i = keySize;
        }

        i--;

        return i;
    }

    /**
     * Chiffre b et retourne sa forme chiffree
     * @param b
     * @return
     */
    public byte encodeByte(byte b) {
        for (int i = 0; i < keySize; i++) {
            state[getNextBlock(i)]++;

            state[i] += (state[getPrevBlock(i)] >> 24) ^ state[getNextBlock(i)];
        }

        byte result = (byte)(state[0] ^ b);
        state[getNextBlock(0)] += b;

        return result;
    }

    /**
     * Dechiffre b et retourne sa forme Dechiffree
     * @param b
     * @return
     */
    public byte decodeByte(byte b) {
        for (int i = 0; i < keySize; i++) {
            state[getNextBlock(i)]++;

            state[i] += (state[getPrevBlock(i)] >> 24) ^ state[getNextBlock(i)];
        }

        byte result = (byte)(state[0] ^ b);
        state[getNextBlock(0)] += result;

        return (byte)result;
    }

    /**
     * Initialise l'object la clee par defaut
     */
    public StreamCipher() {
        state = new int[keySize];

        state[0] = 0x5ae5ae;
        state[1] = 0x54136cb;
        state[2] = 0x9832bced;
        state[3] = 0xbadc0de;
    }

    /**
     * Initialise l'object la clee state
     * @param state
     */
    public StreamCipher(int[] state) {
        this.state = state;
    }
}
