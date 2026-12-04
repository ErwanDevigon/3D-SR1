package License;


import Encoding.ObjectEncoder;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.util.Calendar;

/**
 * Cet objet represente un client
 * @author guyk
 */
public class CustomerEntry implements Comparable {

    /**
     * Nom du client
     */
    protected String name;

    /**
     * Nombre de licence
     */
    protected int licenses;
    /**
     * Numero du client, est utilise pas l'interface web
     */
    protected int id;

    /**
     * Date a laquelle ses licences expirent
     */
    protected DateContainer expiry;

    /**
     * Adresse mac
     */
    protected String macAddress;

    /**
     *
     * @return
     */
    public int getLicenses() {
        return licenses;
    }

    /**
     *
     * @param licenses
     */
    public void setLicenses(int licenses) {
        this.licenses = licenses;
    }

    /**
     *
     * @return
     */
    public String getMacAddress() {
        return macAddress;
    }

    /**
     *
     * @param macAddress
     */
    public void setMacAddress(String macAddress) {
        this.macAddress = macAddress;
    }

    /**
     *
     * @return
     */
    public DateContainer getExpiry() {
        return expiry;
    }

    /**
     *
     * @param exp
     */
    public void setExpiry(DateContainer exp) {
        expiry = exp;
    }

    /**
     *
     * @return
     */
    public int getId() {
        return id;
    }

    /**
     *
     * @param id
     */
    protected void setId(int id) {
        this.id = id;
    }

    /**
     * Met le code en format ligne pour l'afficher dans l'interface web
     * @param code
     * @return
     */
    public String formatCode(String code) {
        String result = "";

        for (int i = 0; i < code.length();) {
            for (int j = 0; j < 60 && i < code.length(); i++, j++) {
                result += code.charAt(i);
            }

            result += "\n";
        }

        return result;
    }

    /*
     * Retourne le code de licence qu isera affiche dans l'interface pour ce client
     */
    /**
     *
     * @return
     */
    public String getLicenseCode() {
        try {
            /*
             * Hash l'adresse mac
             */
            byte[] mac_hash = ObjectEncoder.hashString(macAddress.trim().toUpperCase());
            byte[] license_number = ObjectEncoder.encodeInt(licenses);
            byte[] exp_date = expiry.toByteArray();

            /*
             * La date de generation est utilise pour verifier que le client
             * n'a pas antidate son pc quand il rentre un code de licence
             *
             * On verifie que gen_date est anterieur a now
             */
            Calendar now = Calendar.getInstance();
            now.add(Calendar.DAY_OF_MONTH, -1);
            byte[] gen_date = (new DateContainer(now)).toByteArray();

            /*
             * On fait un hash de toutes les donnees qui constitueront le code de licence
             */
            ByteArrayOutputStream hash_array = new ByteArrayOutputStream();

            hash_array.write(mac_hash, 0, mac_hash.length);
            hash_array.write(license_number, 0, license_number.length);
            hash_array.write(exp_date, 0, exp_date.length);
            hash_array.write(gen_date, 0, gen_date.length);

            /*
             * On signe de hash avec la cle privee pour verifier si c'est un cle forgee par un keygen
             */
            byte[] signed_hash = ObjectEncoder.rsaSign(ObjectEncoder.hashBytes(hash_array.toByteArray()));

            /*
             * Place toutes ces donnees dans un tableau et l'encode pour former le code de licence final
             */
            byte[][] data = {
                signed_hash,
                mac_hash,
                license_number,
                exp_date,
                gen_date};
            return formatCode(ObjectEncoder.toBase64(data));
        } catch (IOException ex) {
            return "Error while generating code";
        }
    }

    /**
     *
     * @return
     */
    public String getName() {
        return name;
    }

    /**
     *
     * @param name
     */
    public void setName(String name) {
        this.name = name;
    }

    /**
     *
     * @param id
     * @param licenses
     * @param name
     * @param mac
     * @param exp
     */
    public CustomerEntry(int id, int licenses, String name, String mac, DateContainer exp) {
        this.name = name;
        this.id = id;
        this.macAddress = mac;
        this.expiry = exp;

        this.licenses = licenses;
    }

    /**
     * Necessaire pour utiliser un set
     */
    @Override
    public int compareTo(Object o) {
        CustomerEntry other = (CustomerEntry)o;
        Integer tid = new Integer(id);
        Integer oid = new Integer(other.id);

        return tid.compareTo(oid);
    }

}
