/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package License;

/**
 * C'etait pour cacher la strucutre interne d'un objet de licence quand j'utilisais un JSP
 * Toujours utilisee mais n'est plus tres utile
 * @author guyk
 */
public class LicenseRecord {
    /**
     *
     */
    protected int id;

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
    public void setId(int id) {
        this.id = id;
    }

    /**
     *
     */
    protected boolean used;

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
    public void setUsed(boolean used) {
        this.used = used;
    }

    /**
     *
     */
    protected String user;

    /**
     *
     * @return
     */
    public String getUser() {
        return user;
    }

    /**
     *
     * @param user
     */
    public void setUser(String user) {
        this.user = user;
    }

    /**
     *
     * @param id
     * @param used
     * @param user
     */
    public LicenseRecord(int id, boolean used, String user) {
        this.id = id;
        this.used = used;
        this.user = user;
    }
}
