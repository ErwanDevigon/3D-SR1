package License;

/**
 * Cette classe represente une licence
 * @author guyk
 */
public class LicenseEntry implements Comparable {
    /**
     * Numero de la license (n'est plus utilise)
     */
    protected int id;
    /**
     * true si la license est utilise
     */
    protected boolean used;
    /**
     * host qui utilise la licence
     */
    protected String hostName;

    /*N'utilise plus le timer pour verifier qu'un client est connecte mais attend que la connexion oscket soit interrompue*/
    //protected Timer timer;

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
     *
     * @return
     */
    public String getHostName() {
        return hostName;
    }

    /**
     *
     * @param user
     */
    protected void setHostName(String user) {
        this.hostName = user;
    }

    /**
     *
     * @return
     */
    public boolean isUsed() {
        return used;
    }

    /**
     *
     * @param used
     */
    protected void setUsed(boolean used) {
        this.used = used;
    }

    /**
     * Marque cette licence comme utilisee
     * @param hostname
     */
    public void use(String hostname) {
        setUsed(true);
        setHostName(hostname);
    }

    /**
     * Marque cette license comme inutilisee
     */
    public void free() {
        setUsed(false);
        setHostName("");
    }

    /**
     *
     * @param id
     */
    public LicenseEntry(int id) {
        this.id = id;
        this.hostName = "";
    }

    /*
     * Est necessaire pour utiliser un set
     */
    @Override
    public int compareTo(Object o) {
        LicenseEntry other = (LicenseEntry)o;
        Integer tid = new Integer(id);
        Integer oid = new Integer(other.id);
        
        return tid.compareTo(oid);
    }
}
