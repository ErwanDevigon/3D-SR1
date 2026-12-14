/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package transform;

import java.io.BufferedOutputStream;
import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.IOException;
import java.io.PrintWriter;
import java.security.SecureRandom;
import java.util.Calendar;
import java.util.LinkedList;
import java.util.List;


/**
 *
 * @author guyk
 */
public class Main {

    StreamCipher cipher;

    public List<Byte> encodeFile(String fname) throws FileNotFoundException, IOException {
        BufferedReader fin = new BufferedReader(new FileReader(fname));
        List<Byte> result = new LinkedList<Byte>();

        ByteArrayOutputStream bout = new ByteArrayOutputStream();
        PrintWriter wout = new PrintWriter(new BufferedOutputStream(bout));


        do {
            String line = fin.readLine();

            if (line == null) {
                break;
            }

            String testline = line.trim();
            if (!testline.isEmpty() && !testline.startsWith("#")) {
                wout.print(line + "\n");
            }
        } while (true);

        fin.close();

        wout.print("\n\n");

        wout.flush();
        for (byte b : bout.toByteArray()) {
            result.add(cipher.encodeByte(b));
        }

        return result;
    }

    /*public List<Byte> getNullByte() {
        List<Byte> result = new LinkedList<Byte>();

        ByteArrayOutputStream bout = new ByteArrayOutputStream();
        PrintWriter wout = new PrintWriter(new BufferedOutputStream(bout));

        wout.print("\0");
        wout.flush();
        
        for (byte b : bout.toByteArray()) {
            result.add(cipher.encodeByte(b));
        }

        return result;
    }*/

    public void encodeFiles() throws InterruptedException, FileNotFoundException, IOException {
        /*Generation de la cle de chiffrage des fichiers*/
        SecureRandom ran = new SecureRandom();

        Calendar now;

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

        int[] state = new int[StreamCipher.keySize];

        state[0] = ran.nextInt();
        state[1] = ran.nextInt();
        state[2] = ran.nextInt();
        state[3] = ran.nextInt();

        /*
         * Sauvegarde la cle pour l'ecrire dans le fichier de sortie
         */

        cipher = new StreamCipher(state.clone());

        /*
         * Cryptage des fichiers
         */

        List<Byte> result = new LinkedList<Byte>();
        result.addAll(encodeFile("../../../02_SCRIPT_PYTHON/stereo_rig-v5h.py"));
        result.addAll(encodeFile("../../../02_SCRIPT_PYTHON/Create_Delete_3DSR1rig-v5j.py"));
        result.addAll(encodeFile("../../../02_SCRIPT_PYTHON/Create_Shelf-v0b.py"));
   
        PrintWriter fout = new PrintWriter(new BufferedOutputStream(new FileOutputStream("../../_OUTPUTS_/stpythoncode.cpp")));

        fout.println("#include \"stpythoncode.h\"");
        fout.println();

        fout.println("int stPythonCode::cipherState[] = {");
        for (int i = 0; i < state.length; i++) {
            fout.print(state[i]);

            if (i != state.length - 1) {
                fout.print(", ");
            }
        }

        fout.println("};");

        fout.println("char stPythonCode::pythonData[] = {");
        int line = 0;
        for (int i = 0; i < result.size(); i++, line++) {
            fout.print(result.get(i));

            fout.print(", ");

            if (line == 15) {
                fout.println();
                line = 0;
            }
        }

        fout.println("0};");
        fout.println();

        fout.println("size_t stPythonCode::getPythonSize() {");
        fout.print("return ");
        fout.print(result.size());
        fout.println(";");
        fout.println("}");
        fout.println();

        fout.flush();
        fout.close();

    }
    public void encodeFiles2() throws InterruptedException, FileNotFoundException, IOException {
        /*Generation de la cle de chiffrage des fichiers*/
        SecureRandom ran = new SecureRandom();

        Calendar now;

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

        int[] state = new int[StreamCipher.keySize];

        state[0] = ran.nextInt();
        state[1] = ran.nextInt();
        state[2] = ran.nextInt();
        state[3] = ran.nextInt();

        /*
         * Sauvegarde la cle pour l'ecrire dans le fichier de sortie
         */

        cipher = new StreamCipher(state.clone());

        /*
         * Cryptage des fichiers
         */

        List<Byte> result = new LinkedList<Byte>();
        result.addAll(encodeFile("../../../02_SCRIPT_PYTHON/stereo_rig-v5h.py"));
        result.addAll(encodeFile("../../../02_SCRIPT_PYTHON/Create_Delete_3DSR1rig-v5j.py"));
        result.addAll(encodeFile("../../../02_SCRIPT_PYTHON/Create_Shelf-v0b.py"));

        PrintWriter fout = new PrintWriter(new BufferedOutputStream(new FileOutputStream("../../../04_COMPILATION/_INPUTS_/stpythoncode.cpp")));


        fout.println("#include \"stpythoncode.h\"");
        fout.println();

        fout.println("int stPythonCode::cipherState[] = {");
        for (int i = 0; i < state.length; i++) {
            fout.print(state[i]);

            if (i != state.length - 1) {
                fout.print(", ");
            }
        }

        fout.println("};");

        fout.println("char stPythonCode::pythonData[] = {");
        int line = 0;
        for (int i = 0; i < result.size(); i++, line++) {
            fout.print(result.get(i));

            fout.print(", ");

            if (line == 15) {
                fout.println();
                line = 0;
            }
        }

        fout.println("0};");
        fout.println();

        fout.println("size_t stPythonCode::getPythonSize() {");
        fout.print("return ");
        fout.print(result.size());
        fout.println(";");
        fout.println("}");
        fout.println();

        fout.flush();
        fout.close();

    }

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws InterruptedException, FileNotFoundException, IOException {
        Main m = new Main();

        m.encodeFiles();
        m.encodeFiles2();
    }
}