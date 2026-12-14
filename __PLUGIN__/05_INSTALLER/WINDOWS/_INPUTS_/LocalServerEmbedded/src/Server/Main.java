/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package Server;

import License.StaticStore;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import javax.xml.transform.Transformer;
import javax.xml.transform.TransformerConfigurationException;
import javax.xml.transform.TransformerException;
import javax.xml.transform.TransformerFactory;
import javax.xml.transform.dom.DOMResult;
import javax.xml.transform.stream.StreamSource;
import org.eclipse.jetty.server.Handler;
import org.eclipse.jetty.server.Server;
import org.eclipse.jetty.server.handler.ContextHandlerCollection;
import org.eclipse.jetty.servlet.ServletContextHandler;
import org.eclipse.jetty.servlet.ServletHolder;
import org.eclipse.jetty.webapp.WebAppContext;
import org.w3c.dom.Node;

/**
 *
 * @author guyk
 */
public class Main {
    /**
     * Utilise pour lire un fichier XML
     */
    protected static TransformerFactory tFactory = TransformerFactory.newInstance();
    /**
     *
     */
    protected static int licensePort = 0;
    /**
     *
     */
    protected static int adminPort = 0;
    
    /**
     * Charge les ports qui devreont etre utilise par le serveur depuis le fichier config.xml
     * @param fileName
     * @throws TransformerConfigurationException
     * @throws FileNotFoundException
     * @throws TransformerException
     */
    protected static void getConfig(String fileName) throws TransformerConfigurationException, FileNotFoundException, TransformerException {
        DOMResult domResult = new DOMResult();
        Transformer transformer = tFactory.newTransformer();

        StreamSource streamSource = new StreamSource(new FileInputStream(fileName));
        transformer.transform(streamSource, domResult);

        Node configNode = domResult.getNode().getFirstChild();

        /**
         * Verifie qu'il sagit du bon type de fichier
         */
        if (!configNode.getNodeName().equals("config")) {
            System.err.print(configNode.getNodeName());
            System.err.println(" is an invalid node name");
            
            throw new FileNotFoundException();
        }

        licensePort = Integer.parseInt(configNode.getAttributes().getNamedItem("licenseport").getNodeValue());
        adminPort = Integer.parseInt(configNode.getAttributes().getNamedItem("adminport").getNodeValue());
    }

    /**
     * Lance le serveur de licence
     * @param port
     * @throws Exception
     */
    protected static void runLicenseServer(int port) throws Exception {
        LicenseServer server = new LicenseServer(port);
        server.start();
    }

    /**
     * Lance l'interface web
     * @param port
     * @param path
     * @throws Exception
     */
    protected static void runWebServer(int port, String path) throws Exception {
        Server server = new Server(port);
        ServletContextHandler root = new ServletContextHandler(server, "/", ServletContextHandler.SESSIONS);
        /*
         Servlet qui affiche l'interface web
         */
        root.addServlet(new ServletHolder(new WebLicense()), "/");

        /*Fichiers images qu isotn dans le sous dossier web*/
        WebAppContext wac = new WebAppContext();
        wac.setContextPath("/web");

        File webFile = new File(new File(path), "web");
        wac.setWar(webFile.getPath());
        server.setHandler(wac);
        server.setStopAtShutdown(true);

        ContextHandlerCollection contextHandlers = new ContextHandlerCollection();
        contextHandlers.setHandlers(new Handler[]{root, wac});
        server.setHandler(contextHandlers);

        server.start();
    }

    /**
     * @param args the command line arguments
     * @throws Exception
     */
    public static void main(String[] args) throws Exception {
        /*
         * On se base sur le dossier courant pour acceder aux fichiers auxquels on a besoin
         * JavaService est configure pour mettre le bon dossier courant
         */
        getConfig("./config.xml");
        StaticStore.LoadLicenseStore("./");

        runLicenseServer(licensePort);
        runWebServer(adminPort, "./");
    }
}
