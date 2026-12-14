package License;




import java.util.TimerTask;

/**
 * Cette classe est appelee par le timer de la licence lorsque le le delai est expire
 * N'est plus utilisee
 * @author guyk
 */
public class LicenseChecker extends TimerTask {

    protected LicenseEntry license;

    public LicenseEntry getLicense() {
        return license;
    }

    @Override
    public void run() {
        license.free();
    }

    public LicenseChecker(LicenseEntry license) {
        this.license = license;
    }
    

}
