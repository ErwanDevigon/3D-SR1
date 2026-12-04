package License;

import Encoding.ObjectEncoder;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.Collections;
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
 * Cette classe gere la liste des clients
 *
 * @author guyk
 */
public class CustomerStore {

    /**
     * Nom du fichier ou sera sauvegarde la liste
     */
    protected String fileName;
    /**
     * Liste des clients
     */
    protected Set<CustomerEntry> customers;
    /**
     * Classe utilisee par l'API XML
     */
    protected static DocumentBuilderFactory documentBuilderFactory = DocumentBuilderFactory.newInstance();
    /**
     * Classe utilisee par l'API XML
     */
    protected static TransformerFactory tFactory = TransformerFactory.newInstance();
    /**
     * Thread de sauvegarde
     */
    final protected StoreSaver storeSaver;
    /**
     * Le client selectionne par le menu
     */
    protected CustomerEntry selectedCustomer;

    /**
     * Retourne le client qu iest selectionne dans l'interface
     * @return
     */
    public CustomerEntry getSelectedCustomer() {
        return selectedCustomer;
    }

    /**
     * Affecte le lcient qu iest selectionne dans l'interface
     * @param selectedCustomer
     */
    public void setSelectedCustomer(CustomerEntry selectedCustomer) {
        this.selectedCustomer = selectedCustomer;
    }

    /**
     * Retourne la liste des clients
     * @return
     */
    public Set<CustomerEntry> getCustomers() {
        return customers;
    }

    /**
     * Retourne le client correspondant a cette identifiant ou null
     * @param customerId
     * @return
     */
    public CustomerEntry getCustomerById(int customerId) {
        for (CustomerEntry customer : customers) {
            if (customer.getId() == customerId) {
                return customer;
            }
        }

        return null;
    }

    /**
     * Retourne un identifiant de client qui n'est pas utilise
     * @return
     */
    public int getFreeCustomerId() {
        int i = 1;

        while (getCustomerById(i) != null) {
            i++;
        }

        return i;
    }

    /**
     * Ajoute un nouveau client a la liste
     * @param id
     * @param licenses
     * @param name
     * @param mac
     * @param exp
     * @return
     */
    public CustomerEntry addCustomer(int id, int licenses, String name, String mac, DateContainer exp) {
        CustomerEntry customer = new CustomerEntry(id, licenses, name, mac, exp);

        customers.add(customer);

        return customer;
    }

    /**
     * Supprime un client
     * @param customer
     */
    public void removeCustomer(CustomerEntry customer) {
        customers.remove(customer);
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
     * Nom du fichier ou est sauvegarde la liste des clients
     * @param fileName
     */
    public CustomerStore(String fileName) {
        this.customers = Collections.synchronizedSet(new TreeSet<CustomerEntry>());
        this.selectedCustomer = null;
        this.fileName = fileName;

        this.storeSaver = new StoreSaver();
    }

    /**
     * Charge cette classe a partir d'un fichier Xml
     *
     * Maintenant ce serait mieux de ne plus utiliser le fichier XML mais une base de donnees SQL
     * car les donnees n'ont plus a etre accessible cote client
     *
     * @param fileName
     * @return
     * @throws TransformerConfigurationException
     * @throws TransformerException
     * @throws FileNotFoundException
     * @throws IOException
     * @throws ClassNotFoundException
     */
    public static CustomerStore load(String fileName) throws TransformerConfigurationException, TransformerException, FileNotFoundException, IOException, ClassNotFoundException {
        CustomerStore result = new CustomerStore(fileName);

        DOMResult domResult = new DOMResult();
        Transformer transformer = tFactory.newTransformer();

        StreamSource streamSource = new StreamSource(new FileInputStream(fileName));
        transformer.transform(streamSource, domResult);

        Node storeNode = domResult.getNode().getFirstChild();

        /**
         * Verifie qu'il sagit du bon type de fichier
         */
        if (!storeNode.getNodeName().equals("customerStore")) {
            System.out.print(storeNode.getNodeName());
            System.out.println(" is an invalid node name");
            throw new FileNotFoundException();
        }

        result.customers.clear();

        for (int i_customer = 0; i_customer < storeNode.getChildNodes().getLength(); i_customer++) {
            Node customerNode = storeNode.getChildNodes().item(i_customer);

            /*
             * Parcour le liste des ndoes et cree un client pour chaque
             */
            CustomerEntry customer = result.addCustomer(
                    Integer.parseInt(customerNode.getAttributes().getNamedItem("id").getNodeValue()),
                    Integer.parseInt(customerNode.getAttributes().getNamedItem("licenses").getNodeValue()),
                    customerNode.getAttributes().getNamedItem("name").getNodeValue(),
                    customerNode.getAttributes().getNamedItem("mac").getNodeValue(),
                    (DateContainer) ObjectEncoder.fromBase64(customerNode.getAttributes().getNamedItem("expiry").getNodeValue()));
        }

        return result;
    }

    /**
     * Sauvegarde cet objet dans un fichier Xml
     *
     * Maintenant ce serait mieux de ne plus utiliser le fichier XML mais une base de donnees SQL
     * car les donnees n'ont plus a etre accessible cote client
     *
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

        Element licenseXml = document.createElement("customerStore");
        document.appendChild(licenseXml);

        /**
         * Parcour le liste des clients et cree un noeud par client
         */
        for (CustomerEntry customer : customers) {
            Element customerElement = document.createElement("customer");
            licenseXml.appendChild(customerElement);

            /*
             * Sauvegarde l'id du client
             */
            Attr customerId = document.createAttribute("id");
            customerId.setValue(String.valueOf(customer.getId()));
            customerElement.setAttributeNode(customerId);

            /*
             * Le nombre de licenses
             */
            Attr customerLicenses = document.createAttribute("licenses");
            customerLicenses.setValue(String.valueOf(customer.getLicenses()));
            customerElement.setAttributeNode(customerLicenses);

            /*
             * Le nom
             */
            Attr customerName = document.createAttribute("name");
            customerName.setValue(customer.getName());
            customerElement.setAttributeNode(customerName);

            /*
             * Son adresse mac
             */
            Attr customerMac = document.createAttribute("mac");
            customerMac.setValue(customer.getMacAddress());
            customerElement.setAttributeNode(customerMac);

            /*
             * La date d'expiration
             */
            Attr customerExpiry = document.createAttribute("expiry");
            customerExpiry.setValue(ObjectEncoder.toBase64(customer.getExpiry()));
            customerElement.setAttributeNode(customerExpiry);
        }

        /*
         * Ecrit le fichier
         */
        DOMSource domSource = new DOMSource(document);
        StreamResult streamResult = new StreamResult(new FileOutputStream(fileName));
        Transformer transformer = tFactory.newTransformer();
        transformer.transform(domSource, streamResult);
    }
}
