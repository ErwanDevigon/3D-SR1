/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package Server;

import Encoding.StreamCipher;
import License.LicenseEntry;
import License.StaticStore;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.LinkedList;
import java.util.List;

/**
 * Deux classes imbriquees
 *
 * Un premier thread cree le serveur socket attend la connexio nde client
 * Quand un client se connecte cree un nouveau thread qu ise chargera de le traiter
 * @author guyk
 */
public class LicenseServer extends Thread {
    /*Les ids de connexion input/output ne sont pas dans le plug-in mais envoyes par le serveur lors de l'obtention de la licence*/
    static final int[] output1 = {1};
    static final int[] output2 = {1, 2, 3, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output3 = {1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output4 = {1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output5 = {1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output6 = {1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output7 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output8 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output9 = {1, 2, 3, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output10 = {1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output11 = {1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output12 = {1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output13 = {1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output14 = {16};
    static final int[] output15 = {16};
    static final int[] output16 = {18};
    static final int[] output17 = {18};
    static final int[] output18 = {17};
    static final int[] output19 = {17};
    static final int[] output20 = {1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output21 = {1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output22 = {1, 2, 3, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    static final int[] output23 = {1, 13, 14, 15, 16, 17, 18, 27, 28, 29, 30, 31};
    static final int[] output24 = {13, 14, 15, 16, 17, 18, 33, 34, 35, 36, 37};
    static final int[] output25 = {1, 13, 14, 15, 16, 17, 18, 25, 27, 28, 29, 30, 31};
    static final int[] output26 = {13, 14, 15, 16, 17, 18, 25, 32, 33, 34, 35, 36, 37};
    static final int[][] serverData = {output1, output2, output3, output4, output5, output6, output7, output8, output9, output10, output11, output12, output13,
        output14, output15, output16, output17, output18, output19, output20, output21, output22, output23, output24, output25, output26};
    /**
     * Socket
     */
    protected ServerSocket server;

    /**
     * Port sur lequel repond le serveur de licence
     */
    protected int port;

    /**
     * Retourne le port sur lequel fonctionne le serveur
     * @return
     */
    public int getPort() {
        return port;
    }

    /**
     * Cette gere la connexion d'un client
     */
    protected class ServerThread extends Thread {

        /**
         * Stream utilise pour recevoir des donnees avec le socket
         */
        protected InputStream in;
        /**
         *  Stream utilise pour envoyer des donnees avec le Socket
         */
        protected OutputStream out;
        /**
         * Stream utilise pour communiquer avec un client connecte
         */
        protected Socket socket;
        /**
         *  Licence attribuee au client connecte sur ce socket
         */
        protected LicenseEntry license = null;
        /**
         *
         */
        protected StreamCipher cipher;

        /**
         * Fonctions qui transforme un int en 4 octets pour envoyer par socket
         * @param v
         * @return
         */
        protected List<Integer> int2array(int v) {
            List<Integer> result = new LinkedList<Integer>();

            for (int i = 0; i < Integer.SIZE / 8; i++) {
                result.add((v >> (i * 8)) & 0xFF);
            }

            return result;
        }

        /**
         * Fonctions qui passe d'octets aux ints
         * @param v
         * @return
         */
        protected int array2int(List<Integer> v) {
            int result = 0;

            for (int i = 0; i < Integer.SIZE / 8; i++) {
                result |= v.get(i) << i * 8;
            }

            return result;
        }

        /**
         * Recoit un int envoye pas le client
         * @return
         * @throws IOException
         */
        protected int readInt() throws IOException {
            List<Integer> result = new LinkedList<Integer>();

            while (result.size() < Integer.SIZE / 8) {
                int byte_read = in.read();

                if (byte_read == -1) {
                    return -1;
                }

                result.add(byte_read);
            }

            return array2int(result);
        }

        /**
         * Renvoi un int crypte au client
         * @param v
         * @throws IOException
         */
        protected void writeInt(int v) throws IOException {
            List<Integer> result = int2array(v);

            for (int i : result) {
                byte t = cipher.encodeByte((byte) i);
                out.write(t);
            }
        }


        /**
         * Renvoi un tableau d'int crypte au client
         * Cette methode sert a contourner un bug qu ifait planter windows si j'envoi tro pd'int un par un
         * @param v
         * @throws IOException
         */
        protected void writeInt(int[] v) throws IOException {
            List<Integer> result = new LinkedList<Integer>();
            for (int i : v) {
                result.addAll(int2array(i));
            }

            byte[] out_array = new byte[result.size()];

            for (int i = 0; i < out_array.length; i++) {
                out_array[i] = cipher.encodeByte(result.get(i).byteValue());
            }

            out.write(out_array);
        }

        /**
         * Envoi les ids de connexion au client
         * @throws IOException
         * @throws InterruptedException
         */
        protected void sendLicenseData() throws IOException, InterruptedException {
            int totalLength = 1;

            for (int[] data_array : serverData) {
                totalLength += data_array.length + 1;
            }

            /*Envoi le nombre d'int qui sont etre envoiye*/
            writeInt(totalLength);
            writeInt(serverData.length);

            /*Pour chaque sortie*/
            for (int[] data_array : serverData) {
                /*Envoi le nombre d'inputs connecte a cette sortie*/
                writeInt(data_array.length);

                /*Envoi les ids des inputs*/
                writeInt(data_array);
            }
        }

        /**
         * Methode princpal pour la demadne de licence
         * @throws IOException
         * @throws InterruptedException
         */
        protected synchronized void requestLicense() throws IOException, InterruptedException {
            license = StaticStore.getInstance().getAvailableLicense();
            if (license != null) { //licence disponible
                String hostname = null;//request.getParameter("host");
                /**
                 * Si le nom de l'hote est null on prend celui fourni par le serveur
                 */
                if (hostname == null) {
                    hostname = socket.getInetAddress().getHostName();
                }

                license.use(hostname);

                /*Renvoi le code 1 si une licence a ete attribuee*/
                writeInt(1);
                /*Envoi ensuite les donnees (ici id des inputs et outputs*/
                sendLicenseData();
            } else { //pas de licence disponible
                if (StaticStore.getInstance().isLicenseActive()) {
                    if (StaticStore.getInstance().isExpired()) {
                        /*Code 2 = licence expiree*/
                        writeInt(2);
                    } else {
                        /*Server if full*/
                        writeInt(3);
                    }
                } else {
                    /*Code 4 = pas de code licence actif*/
                    writeInt(4);
                }
            }
        }

        /**
         * n'est plus utilise car on se base pour la connexion du socket pour savoir si le clietn est toujours actif
         * @throws IOException
         */
        protected synchronized void updateLicense() throws IOException {
            if (license != null) {
                if (license.isUsed()) { //licence occupee
                    //cel a va mettre a jour le timer de la licen
                    license.use(license.getHostName());

                    writeInt(1);
                } else { //licence pas occupee
                    writeInt(0);
                }
            } else {
                writeInt(0);
            }
        }

        /**
         * n'est plus utilise car on se base pour la connexion du socket pour savoir si le clietn est toujours actif
         */
        protected synchronized void releaseLicense() {
            if (license != null) {
                if (license.isUsed()) { //licence occupee
                    license.free();
                } else { //licence pas occupee
                    System.err.println(socket.getInetAddress().getHostName() + " tried to release unused license");
                }
            } else {
                System.err.println(socket.getInetAddress().getHostName() + " didn't have a license to release");
            }
        }

        /**
         * Methode appelee pour initialiser la connexion navec un client
         * @throws IOException
         * @throws InterruptedException
         */
        protected void newClient() throws IOException, InterruptedException {
            int[] state = new int[StreamCipher.keySize];

            /*
             * On attend qu'il nous ait envoye la clee de cryptage de la connexion
             */
            for (int i = 0; i < StreamCipher.keySize; i++) {
                state[i] = readInt();
            }

            cipher = new StreamCipher(state);

            StaticStore.lock();
            try {
                /*
                 * On essaye ensuite d'obtenir une licence
                 */
                requestLicense();
            } finally {
                StaticStore.unlock();
            }
        }

        /**
         * Attend qu'un client soit deconnecte
         * @throws IOException
         */
        protected void handleClient() throws IOException {
            do {
                readInt();

                StaticStore.lock();
                try {
                    socket.close();
                    releaseLicense();
                    return;
                } finally {
                    StaticStore.unlock();
                }
            } while (true);
        }

        /*Quand un client vient de se connecter on arrive ici*/
        @Override
        public void run() {
            try {
                newClient();

                if (license != null) {
                    handleClient();
                } else {
                    socket.close();
                }
            } catch (InterruptedException ex) {
                releaseLicense();
                return;
            } catch (IOException ex) {
                releaseLicense();
                return;
            }
        }

        /**
         *
         * @param socket
         * @throws IOException
         */
        public ServerThread(Socket socket) throws IOException {
            this.socket = socket;

            in = socket.getInputStream();
            out = socket.getOutputStream();
        }
    }

    /*
     * Demarrage du serveur de licence
     *
     *
     */
    @Override
    public void run() {
        /*
         * Creation du socket
         */
        try {
            server = new ServerSocket(port);
        } catch (IOException ex) {
            System.err.println("Cannot create server on port " + port);
            System.exit(0);
        }

        while (true) {
            Thread th = null;
            /*
             * Quand on clietn se connecte on cree un nouveau thread
             */
            try {
                th = new ServerThread(server.accept());
            } catch (IOException ex) {
                System.err.println("Error while accepting connection");
            }

            if (th != null) {
                th.start();
            }
        }
    }

    /**
     * Cree le serveur sur le port
     * @param port
     */
    public LicenseServer(int port) {
        this.port = port;
    }
}
