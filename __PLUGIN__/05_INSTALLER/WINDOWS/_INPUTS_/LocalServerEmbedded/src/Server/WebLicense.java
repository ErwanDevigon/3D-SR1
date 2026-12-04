/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */
package Server;

import License.InvalidCodeException;
import License.InvalidExpException;
import License.InvalidGenException;
import License.InvalidMacException;
import License.LicenseRecord;
import License.StaticStore;
import License.UiProxy;
import License.ValidCodeException;
import java.io.IOException;
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.List;
import javax.servlet.ServletException;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

/**
 *
 * @author guyk
 */
public class WebLicense extends HttpServlet {

    UiProxy proxy;

    /** 
     * Processes requests for both HTTP <code>GET</code> and <code>POST</code> methods.
     * @param request servlet request
     * @param response servlet response
     * @throws ServletException if a servlet-specific error occurs
     * @throws IOException if an I/O error occurs
     */
    protected void processRequest(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {
        response.setContentType("text/html;charset=UTF-8");
        PrintWriter out = response.getWriter();

        proxy = new UiProxy();

        /*Si l'utilisateur a clicke sur le bouton pour quitter le serveur*/
        String shutdown = request.getParameter("shutdown");
        if (shutdown != null) {
            StaticStore.terminate(3000);

            try {
                out.println("<html>");
                out.println("<head>");
                out.println("<link rel=\"stylesheet\" href=\"web/style.css\" type=\"text/css\">");
                out.println("<title>3D-SR1 License Manager</title>");
                out.println("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=UTF-8\">");
                out.println("</head>");
                out.println("<body>");
                out.println("Shuting down...");
                out.println("</body>");
                out.println("</html>");
            } finally {
                out.close();
            }
        } else {

            /*Si il la rentre un code de licence*/
            String code = request.getParameter("license");

            List<String> codeValid = new LinkedList<String>();

            /*
             * On affiche le message qui correspond au resultat
             */
            if (code != null) {
                try {
                    proxy.setLicenseCode(code);
                } catch (InvalidCodeException ex) {
                    codeValid.add("<br>");
                    codeValid.add("<div align=\"center\">");
                    codeValid.add("<span style=\"border: solid red; background: pink; color: red; padding: 10px;\">ERROR : Invalid code</span>");
                    codeValid.add("</div>");
                    codeValid.add("<br>");
                    codeValid.add("<br>");
                } catch (InvalidMacException ex) {
                    codeValid.add("<br>");
                    codeValid.add("<div align=\"center\">");
                    codeValid.add("<span style=\"border: solid red; background: pink; color: red; padding: 10px;\">ERROR : MAC addresses don't match</span>");
                    codeValid.add("</div>");
                    codeValid.add("<br>");
                    codeValid.add("<br>");
                } catch (InvalidExpException ex) {
                    codeValid.add("<br>");
                    codeValid.add("<div align=\"center\">");
                    codeValid.add("<span style=\"border: solid red; background: pink; color: red; padding: 10px;\">ERROR : This code is expired</span>");
                    codeValid.add("</div>");
                    codeValid.add("<br>");
                    codeValid.add("<br>");
                } catch (InvalidGenException ex) {
                    codeValid.add("<br>");
                    codeValid.add("<div align=\"center\">");
                    codeValid.add("<span style=\"border: solid red; background: pink; color: red; padding: 10px;\">ERROR : This code was generated after this computer date</span>");
                    codeValid.add("</div>");
                    codeValid.add("<br>");
                    codeValid.add("<br>");
                } catch (ValidCodeException ex) {
                    codeValid.add("<br>");
                    codeValid.add("<div align=\"center\">");
                    codeValid.add("<span style=\"border: solid green; background: greenyellow; color: green; padding: 10px;\">SUCCESS : License code accepted</span>");
                    codeValid.add("</div>");
                    codeValid.add("<br>");
                    codeValid.add("<br>");
                }
            }

            proxy.lock();
            try {
                out.println("<html>");
                out.println("<head>");
                out.println("<link rel=\"stylesheet\" href=\"web/style.css\" type=\"text/css\">");
                out.println("<title>3D-SR1 License Manager</title>");
                out.println("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=UTF-8\">");
                out.println("</head>");
                out.println("<body>");
                out.println("<div align=\"center\">");
                out.println("<table style=\"border: none\">");
                out.println("<tr style=\"border: none\">");
                out.println("<td style=\"border: none;width:30%\"></td>");
                out.println("<td style=\"border: none\">");
                out.println("<a href=\"http://www.3d-sr1.com\"><img style=\"border: none\" src=\"web/Logo.jpg\" alt=\"Logo\"></a>");
                out.println("</td>");
                out.println("<td style=\"border: none;width:30%\"><a href=\"?shutdown=true\">Shutdown</a></td>");
                out.println("</tr>");
                out.println("</table>");
                out.println("</div>");
                out.println("<br>");


                if (code != null) {
                    for (String line : codeValid) {
                        out.println(line);
                    }
                } else {
                    if (proxy.isLicenseActive()) {
                        if (proxy.isExpired()) {
                            out.println("<br>");
                            out.println("<div align=\"center\">");
                            out.println("<span style=\"border: solid red; background: pink; color: red; padding: 10px;\">ERROR : Your license is expired</span>");
                            out.println("</div>");
                            out.println("<br>");
                            out.println("<br>");
                        }
                    } else {
                        out.println("<br>");
                        out.println("<div align=\"center\">");
                        out.println("<span style=\"border: solid #0174DF; background: #D0E3FA; color: black; padding: 10px;\">You must enter your license code</span>");
                        out.println("</div>");
                        out.println("<br>");
                        out.println("<br>");
                    }
                }

                out.println("<div align=\"center\">");
                out.println("<table style=\"width: 70%\">");
                out.println("<tr>");
                out.println("<th style=\"width: 33%\">");
                out.println("Number of license");
                out.println("</th>");
                out.println("<th style=\"width: 33%\">");
                out.println("Expires the");
                out.println("</th>");
                out.println("<th style=\"width: 34%\">");
                out.println("Mac Address");
                out.println("</th>");
                out.println("</tr>");
                out.println("<tr>");
                out.println("<td>");
                out.print(proxy.getNumberOfLicense());
                out.println("</td>");
                out.println("<td>");
                out.print(proxy.getExpiryDate());
                out.println("</td>");
                out.println("<td>");
                out.print(proxy.getMacAddress());
                out.println("</td>");
                out.println("</tr>");
                out.println("</table>");
                out.println("</div>");
                out.println("<br>");

                out.println("<div align=\"center\">");
                out.println("<form method=\"post\" action=\"\" enctype=\"x-www-form-urlencoded\">");
                out.println("<table style=\"width: 70%\">");
                out.println("<tr>");
                out.println("<th colspan=\"3\">");
                out.println("Enter your license code");
                out.println("</th>");
                out.println("</tr>");
                out.println("<tr>");
                out.println("<td style=\"border-right: none;width: 10%\">");
                out.println("</td>");
                out.println("<td style=\"border-left: none;border-right: none;width: 80%\">");
                out.println("<textarea cols=\"\" rows=\"5\" name=\"license\"></textarea>");
                out.println("</td>");
                out.println("<td style=\"border-left: none; width: 10%\">");
                out.println("<input type=\"image\" src=\"web/Arrow-64.png\" style=\"border:0;background-color:transparent;\">");
                out.println("</td>");
                out.println("</tr>");
                out.println("</table>");
                out.println("</form>");
                out.println("</div>");
                out.println("<br>");

                out.println("<div align=\"center\">");
                out.println("<table style=\"width: 70%\">");
                out.println("<tr>");
                out.println("<th colspan=\"3\">");
                out.println("Licenses");
                out.println("</th>");
                out.println("</tr>");
                out.println("<tr>");
                out.println("<th style=\"width : 20%\">");
                out.println("Id");
                out.println("</th>");
                out.println("<th style=\"width : 20%\">");
                out.println("Status");
                out.println("</th>");
                out.println("<th style=\"width : 60%\">");
                out.println("User");
                out.println("</th>");
                out.println("</tr>");

                List<LicenseRecord> licenses = proxy.getLicenseList();
                for (LicenseRecord license : licenses) {

                    out.println("<tr>");
                    out.println("<td>");
                    out.print(license.getId());
                    out.println("</td>");
                    out.println("<td>");

                    if (license.isUsed()) {

                        out.println("<img src=\"web/Circle-red-64.png\" alt=\"Used\">");
                    } else {

                        out.println("<img src=\"web/Circle-green-64.png\" alt=\"Unused\">");
                    }

                    out.println("</td>");
                    out.println("<td>");
                    out.print(license.getUser());
                    out.println("</td>");
                    out.println("</tr>");
                }
                out.println("</table>");
                out.println("</div>");
                out.println("</body>");
                out.println("</html>");


            } finally {
                out.close();
                proxy.unlock();
            }
        }
    }

// <editor-fold defaultstate="collapsed" desc="HttpServlet methods. Click on the + sign on the left to edit the code.">
    /**
     * Handles the HTTP <code>GET</code> method.
     * @param request servlet request
     * @param response servlet response
     * @throws ServletException if a servlet-specific error occurs
     * @throws IOException if an I/O error occurs
     */
    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {
        processRequest(request, response);


    }

    /** 
     * Handles the HTTP <code>POST</code> method.
     * @param request servlet request
     * @param response servlet response
     * @throws ServletException if a servlet-specific error occurs
     * @throws IOException if an I/O error occurs
     */
    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {
        processRequest(request, response);


    }

    /** 
     * Returns a short description of the servlet.
     * @return a String containing servlet description
     */
    @Override
    public String getServletInfo() {
        return "Short description";

    }// </editor-fold>
}
