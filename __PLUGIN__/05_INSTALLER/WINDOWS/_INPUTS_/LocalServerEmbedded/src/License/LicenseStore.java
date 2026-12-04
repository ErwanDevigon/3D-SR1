package License;

import Encoding.FileInputDecoder;
import Encoding.FileOutputEncoder;
import Encoding.ObjectEncoder;
import java.io.ByteArrayOutputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.net.InetAddress;
import java.net.NetworkInterface;
import java.net.SocketException;
import java.net.UnknownHostException;
import java.text.DateFormat;
import java.util.Calendar;
import java.util.Collections;
import java.util.LinkedList;
import java.util.List;
import java.util.Set;
import java.util.TreeSet;
import javax.xml.parsers.DocumentBuilder;
import javax.xml.parsers.DocumentBuilderFactory;
import javax.xml.parsers.ParserConfigurationException;
import javax.xml.transform.Transformer;
import javax.xml.transform.TransformerConfigurationException;
import javax.xml.transform.TransformerException;
import javax.xml.transform.TransformerFactory;
import javax.xml.transform.dom.DOMResult;
import javax.xml.transform.dom.DOMSource;
import javax.xml.transform.stream.StreamResult;
import javax.xml.transform.stream.StreamSource;
import org.w3c.dom.Attr;
import org.w3c.dom.Document;
import org.w3c.dom.Element;
import org.w3c.dom.Node;

/**
 * Classe principale qui s'occupe de gerer la liste des licence, le code de licence, de la charger ou de la sauvegarder
 * @author guyk
 */
public class LicenseStore {

    /**
     * Nom du fichier ou sera sauvegarde la liste
     */
    protected String fileName;
    /**
     * Classes utilisees par l'API XML
     */
    protected static DocumentBuilderFactory documentBuilderFactory = DocumentBuilderFactory.newInstance();
    /**
     * Utilise pour manipuler des fichier XML
     */
    protected static TransformerFactory tFactory = TransformerFactory.newInstance();
    /**
     * Liste des licences
     * On utilise un set pour garantir l'uunicite des Id
     */
    protected Set<LicenseEntry> licenses;
    /**
     * Thread de sauvegarde
     */
    final protected StoreSaver storeSaver;

    /*
     * Signature du code
     */
    byte[] signature;
    /*
     * Hash de l'adresse mac a laqu'elle est affecte le code
     */
    byte[] mac_hash;
    /*
     * Date d'exo du code
     */
    DateContainer exp_date;
    /*
     * Date de geenration du code
     */
    DateContainer gen_date;

    /**
     * Retourne la date d'expiration dans un format texte
     * @return
     */
    public String getExpiryDate() {
        if (isLicenseActive()) {
            DateFormat df = DateFormat.getDateInstance(0);
            df.setCalendar(exp_date.toCalendar());
            return df.format(exp_date.toCalendar().getTime());
        } else {
            return "Expiry date is not defined";
        }
    }

    /**
     * Retourne la date d'expiration
     * @return
     */
    public DateContainer getExpDate() {
        return exp_date;
    }

    /**
     * Retourne true si il y a un code de licence actif
     * @return
     */
    public boolean isLicenseActive() {
        return exp_date != null;
    }

    /**
     * Retourne true sir le code de licence est expire
     * @return
     */
    public boolean isExpired() {
        DateContainer now = new DateContainer(Calendar.getInstance());
        if (isLicenseActive()) {
            return !now.isBefore(exp_date);
        } else {
            return true;
        }
    }

    /**
     * Retourne la lsite des licence pour les afficher dans la page web
     * Utilise des object intermediaires LicenseRecord
     * Au depart c'etait utilise pour masquer le fonctionnement interne mais ce n'est plus tres utile
     * car on utilise plus de jsp
     * @return
     */
    public List<LicenseRecord> getLicenseList() {
        List<LicenseRecord> result = Collections.synchronizedList(new LinkedList<LicenseRecord>());

        for (LicenseEntry license : licenses) {
            result.add(new LicenseRecord(license.getId(), license.isUsed(), license.getHostName()));
        }

        return result;
    }

    /**
     * Met un nouveau nombre de licences a l'utilisateur
     * @param number
     * @return
     */
    public boolean setLicenseNumber(int number) {
        if (number > licenses.size()) {
            for (; licenses.size() < number;) {
                addLicense(getFreeLicenseId());
            }
        } else {
            for (; number < licenses.size();) {
                LicenseEntry license = getAvailableLicense();

                if (license == null) {/*Si on ne peut plus enlever de licences*/
                    return false;
                }

                removeLicense(license);
            }
        }
        return true;
    }

    /**
     * Retourne la license correspondant a cet id
     * @param licenseId
     * @return
     */
    public LicenseEntry getLicenseById(int licenseId) {
        for (LicenseEntry license : licenses) {
            if (license.getId() == licenseId) {
                return license;
            }
        }

        return null;
    }

    /**
     * Retourne une licence disponible pour ce client ou null si il n'y en a pas
     * @return
     */
    public LicenseEntry getAvailableLicense() {
        if (exp_date != null) {
            DateContainer now = new DateContainer(Calendar.getInstance());
            if (now.isBefore(exp_date)) {
                for (LicenseEntry license : licenses) {
                    if (now.isBefore(exp_date)) {
                        if (!license.isUsed()) {
                            return license;
                        }
                    }
                }
            }
        }

        return null;
    }

    /**
     * Ajoute un nouveau object licence
     * Ne sert plus a grand chose depuis qu'il n'y a plus de serveur de licence internet
     * @param id
     * @return
     */
    public LicenseEntry addLicense(int id) {
        LicenseEntry license = new LicenseEntry(id);

        licenses.add(license);

        return license;
    }

    /**
     * Supprime une licence
     * @param license
     */
    public void removeLicense(LicenseEntry license) {
        licenses.remove(license);
    }

    /**
     * Retourne un identifiant de licence qui n'est pas utilise
     * @return
     */
    public int getFreeLicenseId() {
        int i = 1;

        while (getLicenseById(i) != null) {
            i++;
        }

        return i;
    }

    /**
     * Signal au Thread de sauvegarde qui l'objet a ete modifie
     */
    public void triggerSave() {
        /**
         * Au premier appel on lance le thread
         */
        if (!storeSaver.isAlive()) {
            System.out.println("Starting saver");

            this.storeSaver.start();
        }

        System.out.println("Sending notify");
        synchronized (storeSaver) {
            storeSaver.notifyAll();
        }
    }

    /**
     * Enleve les \n et les espaces du code
     * @param code
     * @return
     */
    public String unformatCode(String code) {
        String result = "";

        for (int i = 0; i < code.length(); i++) {
            char c = code.charAt(i);
            if (c != '\n' && c != '\r' && c != ' ') {
                result += c;
            }
        }

        return result;
    }

    /**
     * Verifie que la date de generation ud nouveau code est avant la date actuelle
     * @param check_gen_date
     * @return
     */
    public boolean validateGenDate(DateContainer check_gen_date) {
        DateContainer now = new DateContainer(Calendar.getInstance());
        return check_gen_date.isBefore(now);
    }

    /**
     * Verifie que la date d'expiration nouveau code est après la date actuelle
     * @param check_exp_date
     * @return
     */
    public boolean validateExpDate(DateContainer check_exp_date) {
        DateContainer now = new DateContainer(Calendar.getInstance());
        return now.isBefore(check_exp_date);
    }

    /**
     * Verifie que l'adresse mac du nouveau code correspond a notre adresse mac
     * @param hash
     * @return
     * @throws IOException
     */
    public boolean validateMacAddress(byte[] hash) throws IOException {
        /*On hash notre adresse mac*/
        byte[] this_hash = ObjectEncoder.hashString(getMacAddress().trim().toUpperCase());

        boolean result = false;

        /*
         * On comapre les hash
         */
        if (hash.length == this_hash.length && hash.length > 0) {
            result = true;

            for (int i = 0; i < hash.length; i++) {
                result &= hash[i] == this_hash[i];
            }
        }

        return result;
    }

    /**
     * Verifie le nouveau code de license que rentre le client
     * @param code
     * @throws InvalidCodeException
     * @throws InvalidMacException
     * @throws InvalidExpException
     * @throws InvalidGenException
     * @throws ValidCodeException
     */
    public void setLicenseCode(String code) throws InvalidCodeException, InvalidMacException, InvalidExpException, InvalidGenException, ValidCodeException {
        try {
            byte[][] data = (byte[][]) ObjectEncoder.fromBase64(unformatCode(code));

            signature = data[0];

            /*Verification de la signature*/

            ByteArrayOutputStream hash_array = new ByteArrayOutputStream();

            hash_array.write(data[1], 0, data[1].length);
            hash_array.write(data[2], 0, data[2].length);
            hash_array.write(data[3], 0, data[3].length);
            hash_array.write(data[4], 0, data[4].length);

            byte[] hash = ObjectEncoder.hashBytes(hash_array.toByteArray());
            byte[] signed_hash = ObjectEncoder.rsaUnsign(signature);

            /*
             * Compare le hash signe et le hash que l'on a recalcule
             */
            boolean result = false;
            if (hash.length == signed_hash.length && hash.length > 0) {
                result = true;

                for (int i = 0; i < hash.length; i++) {
                    result &= hash[i] == signed_hash[i];
                }
            }

            if (result) {
                /*Verification que la date de generation < maintenant*/
                DateContainer tmp_gen_date = new DateContainer(data[4]);
                if (validateGenDate(tmp_gen_date)) {
                    DateContainer tmp_exp_date = new DateContainer(data[3]);
                    if (validateExpDate(tmp_exp_date)) {
                        /*
                         * Verifie que l'adresse mac est la bonne
                         */
                        if (validateMacAddress(data[1])) {
                            mac_hash = data[1];
                            setLicenseNumber(ObjectEncoder.decodeInt(data[2]));
                            exp_date = tmp_exp_date;
                            gen_date = tmp_gen_date;

                            /*
                             * Le code de licence est valide alors on sauvegarde l'etait de la classe
                             */
                            triggerSave();

                            throw new ValidCodeException();
                        } else {
                            throw new InvalidMacException();
                        }
                    } else {
                        throw new InvalidExpException();
                    }
                } else {
                    throw new InvalidGenException();
                }
            }
        } catch (ClassNotFoundException ex) {
            throw new InvalidCodeException();
        } catch (IOException ex) {
            throw new InvalidCodeException();
        }
    }

    /**
     * Initialise un nouvelle collection de license
     * Filename et le fichier de sauvegarde (record.db)
     * @param filename
     */
    public LicenseStore(String filename) {
        this.storeSaver = new StoreSaver();
        this.licenses = Collections.synchronizedSet(new TreeSet<LicenseEntry>());
        this.fileName = filename;
    }

    /**
     * Retourne l'adresse mac du pc
     * @return
     */
    static public String getMacAddress() {
        try {
            InetAddress address = InetAddress.getLocalHost();
            /*
             * Get NetworkInterface for the current host and then read the
             * hardware address.
             */
            NetworkInterface ni = NetworkInterface.getByInetAddress(address);


            if (ni != null) {
                byte[] mac = ni.getHardwareAddress();
                if (mac != null) {
                    /*
                     * Extract each array of mac address and convert it to hexa with the
                     * following format 08-00-27-DC-4A-9E.
                     */

                    StringBuilder buffer = new StringBuilder();
                    for (int i = 0; i
                            < mac.length; i++) {
                        buffer.append(String.format("%02X%s", mac[i], (i < mac.length - 1) ? "-" : ""));
                    }

                    return buffer.toString();
                } else {
                    return "Address doesn't exist or is not accessible";
                }
            } else {
                return "Network Interface for the specified address is not found";
            }
        } catch (UnknownHostException e) {
            return "UnknownHostException";
        } catch (SocketException e) {
            return "SocketException";
        }
    }

    /**
     * Charge cette classe a partir d'un fichier Xml
     * @param fileName
     * @return
     * @throws TransformerConfigurationException
     * @throws TransformerException
     * @throws FileNotFoundException
     * @throws IOException
     * @throws ClassNotFoundException
     */
    public static LicenseStore load(String fileName) throws TransformerConfigurationException, TransformerException, FileNotFoundException, IOException, ClassNotFoundException {
        LicenseStore result = new LicenseStore(fileName);

        DOMResult domResult = new DOMResult();
        Transformer transformer = tFactory.newTransformer();

        StreamSource streamSource = new StreamSource(new FileInputDecoder(fileName));
        transformer.transform(streamSource, domResult);

        Node storeNode = domResult.getNode().getFirstChild();

        /**
         * Verifie qu'il sagit du bon type de fichier
         */
        if (!storeNode.getNodeName().equals("licenseStore")) {
            System.out.print(storeNode.getNodeName());
            System.out.println(" is an invalid node name");
            throw new FileNotFoundException();
        }

        result.licenses.clear();

        /*
         * On recharge les informations qui avait ete sauvegardee
         */
        byte[] tmp_signature = (byte[]) ObjectEncoder.fromBase64(storeNode.getAttributes().getNamedItem("signature").getNodeValue());
        byte[] tmp_mac = (byte[]) ObjectEncoder.fromBase64(storeNode.getAttributes().getNamedItem("mac").getNodeValue());
        byte[] encoded_number = ObjectEncoder.encodeInt(Integer.valueOf(storeNode.getAttributes().getNamedItem("number").getNodeValue()));
        byte[] tmp_exp = (byte[]) ObjectEncoder.fromBase64(storeNode.getAttributes().getNamedItem("expiry").getNodeValue());
        byte[] tmp_gen = (byte[]) ObjectEncoder.fromBase64(storeNode.getAttributes().getNamedItem("gen").getNodeValue());
        byte[] tmp_write = (byte[]) ObjectEncoder.fromBase64(storeNode.getAttributes().getNamedItem("write").getNodeValue());

        /*
         * Et on effectue les memes verifications que lorsque l'o nrentre un nouveau code de licence
         */
        ByteArrayOutputStream hash_array = new ByteArrayOutputStream();

        hash_array.write(tmp_mac, 0, tmp_mac.length);
        hash_array.write(encoded_number, 0, encoded_number.length);
        hash_array.write(tmp_exp, 0, tmp_exp.length);
        hash_array.write(tmp_gen, 0, tmp_gen.length);

        boolean compare = false;

        byte[] hash = ObjectEncoder.hashBytes(hash_array.toByteArray());
        byte[] signed_hash = ObjectEncoder.rsaUnsign(tmp_signature);

        /*Verifie les donnes chargees depuis le fichier*/


        if (hash.length == signed_hash.length && hash.length > 0) {
            compare = true;

            for (int i = 0; i < hash.length; i++) {
                compare &= hash[i] == signed_hash[i];
            }
        }

        if (compare) {
            /*Verifie que l'on ne soit pas revenu en arriere par rapport a la date de generation du fichier*/
            DateContainer write_date = new DateContainer(tmp_write);
            DateContainer now = new DateContainer(Calendar.getInstance());
            compare = write_date.isBefore(now);

            if (compare) {
                /*Compare les adresses mac*/
                byte[] this_mac = ObjectEncoder.hashString(getMacAddress().trim().toUpperCase());

                compare = false;

                if (tmp_mac.length == this_mac.length && tmp_mac.length > 0) {
                    compare = true;

                    for (int i = 0; i < tmp_mac.length; i++) {
                        compare &= tmp_mac[i] == this_mac[i];
                    }
                }

                if (compare) {
                    result.signature = tmp_signature;

                    result.mac_hash = tmp_mac;

                    result.exp_date = new DateContainer(tmp_exp);
                    /*Ne cree les licenses que si l'on a pas depasser la date d'expiration*/


                    if (now.isBefore(result.exp_date)) {
                        result.setLicenseNumber(ObjectEncoder.decodeInt(encoded_number));
                    }

                    result.gen_date = new DateContainer(tmp_gen);
                }
            }
        }

        /*Si on a pas pu charger de licence valide on cree un store vide*/
        if (!compare) {
            result = new LicenseStore(fileName);
        }

        return result;


    }

    /**
     * Sauvegarde cet objet dans un fichier Xml
     * @throws FileNotFoundException
     * @throws ParserConfigurationException
     * @throws TransformerConfigurationException
     * @throws TransformerException
     * @throws IOException
     */
    public void save() throws FileNotFoundException, ParserConfigurationException, TransformerConfigurationException, TransformerException, IOException {
        DocumentBuilder documentBuilder;

        documentBuilder = documentBuilderFactory.newDocumentBuilder();

        Document document = documentBuilder.newDocument();

        Element licenseXml = document.createElement("licenseStore");
        document.appendChild(licenseXml);

        /*
         * On sauvegarde la signature du code de license
         */
        Attr licenseSig = document.createAttribute("signature");
        licenseSig.setValue(ObjectEncoder.toBase64(signature));
        licenseXml.setAttributeNode(licenseSig);

        /*
         * Le hash de l'adresse mac du code de licence
         */
        Attr licenseMac = document.createAttribute("mac");
        licenseMac.setValue(ObjectEncoder.toBase64(mac_hash));
        licenseXml.setAttributeNode(licenseMac);

        /*
         * Le nombre de licence
         */
        Attr licenseNumber = document.createAttribute("number");
        licenseNumber.setValue(String.valueOf(licenses.size()));
        licenseXml.setAttributeNode(licenseNumber);

        /*
         * La date d'expiration
         */
        Attr licenseExpiry = document.createAttribute("expiry");
        licenseExpiry.setValue(ObjectEncoder.toBase64(exp_date.toByteArray()));
        licenseXml.setAttributeNode(licenseExpiry);

        /*
         * La date a laquelle a ete genere le code
         */
        Attr licenseGen = document.createAttribute("gen");
        licenseGen.setValue(ObjectEncoder.toBase64(gen_date.toByteArray()));
        licenseXml.setAttributeNode(licenseGen);

        /*
         * Sert a verifier que la date du serveur n'est pas ete ramene en arriere entre deux lacnements
         */
        Attr licenseWrite = document.createAttribute("write");
        licenseWrite.setValue(ObjectEncoder.toBase64((new DateContainer(Calendar.getInstance())).toByteArray()));
        licenseXml.setAttributeNode(licenseWrite);

        /*
         * Ecrit le fichier
         */
        DOMSource domSource = new DOMSource(document);
        StreamResult streamResult = new StreamResult(new FileOutputEncoder(fileName));
        Transformer transformer = tFactory.newTransformer();
        transformer.transform(domSource, streamResult);

    }
}
