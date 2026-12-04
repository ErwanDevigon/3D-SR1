<%-- 
    Document   : index
    Created on : 7 juil. 2010, 18:47:59
    Author     : guyk
--%>

<%@page import="License.StaticStore"%>
<%@page import="License.DateContainer"%>
<%@page import="java.util.Calendar"%>
<%@page import="Encoding.ObjectEncoder"%>
<%@page import="License.CustomerEntry"%>
<%@page import="java.util.logging.Logger"%>
<%@page import="javax.xml.transform.TransformerException"%>
<%@page import="java.util.logging.Level"%>
<%@page import="javax.xml.transform.TransformerConfigurationException"%>
<%@page import="java.io.FileNotFoundException"%>
<%@page import="java.io.IOException"%>
<%@page import="License.CustomerStore"%>
<%@page contentType="text/html" pageEncoding="ISO-8859-1"%>

<%! protected String errorMessage = "";%>

<%!    private static final char c[] = {'<', '>', '&', '\"'};
    private static final String expansion[] = {"&lt;", "&gt;", "&amp;",
        "&quot;"};

    /*Format les donnees textuelles comme le nom du client pour aviter les XSS*/
    public static String HTMLEncode(String s) {
        StringBuffer st = new StringBuffer();
        for (int i = 0; i < s.length(); i++) {
            boolean copy = true;
            char ch = s.charAt(i);
            for (int j = 0; j < c.length; j++) {
                if (c[j] == ch) {
                    st.append(expansion[j]);
                    copy = false;
                    break;
                }
            }
            if (copy) {
                st.append(ch);
            }
        }
        return st.toString();
    }

    public static String getCookieValue(Cookie[] cookies, String name, String def) {
        if (cookies != null) {
            for (Cookie c : cookies) {
                if (c.getName().equals(name)) {
                    return c.getValue();
                }
            }
        }

        return def;
    }
%>

<%!    protected void addCustomer(HttpServletRequest request) throws IOException {
        String name = request.getParameter("name");
        if (name != null) {
            if (!name.equals("")) {
                Calendar date = Calendar.getInstance();
                date.add(Calendar.MONTH, 1);
                StaticStore.getInstance().setSelectedCustomer(StaticStore.getInstance().addCustomer(StaticStore.getInstance().getFreeCustomerId(), 0, name.trim(), "", new DateContainer(date)));

                StaticStore.getInstance().triggerSave();
            } else {
                errorMessage = "You must enter a customer name";
            }
        } else {
            errorMessage = "Invalid parameters";
        }
    }

    protected void updateCustomer(HttpServletRequest request) throws IOException {
        String id = request.getParameter("id");
        String name = request.getParameter("name");
        String number = request.getParameter("number");
        String mac = request.getParameter("mac");
        String year = request.getParameter("year");
        String month = request.getParameter("month");
        String day = request.getParameter("day");

        if (id != null && name != null && number != null && mac != null && year != null && month != null && day != null) {
            CustomerEntry customer = StaticStore.getInstance().getCustomerById(Integer.parseInt(id));
            if (customer != null) {
                customer.setName(name.trim());
                customer.setLicenses(Integer.valueOf(number));
                customer.setMacAddress(mac.trim());

                /*On passe par un calendar pour valider la date entree*/
                Calendar date = Calendar.getInstance();
                date.set(Calendar.YEAR, Integer.valueOf(year));
                date.set(Calendar.MONTH, Integer.valueOf(month));
                date.set(Calendar.DATE, Integer.valueOf(day));
                customer.setExpiry(new DateContainer(date));

                StaticStore.getInstance().triggerSave();
            } else {
                errorMessage = "Customer not found";
            }
        } else {
            errorMessage = "Invalid parameters";
        }
    }

    protected void removeCustomer(HttpServletRequest request) throws IOException {
        if (StaticStore.getInstance().getSelectedCustomer() != null) {
            StaticStore.getInstance().removeCustomer(StaticStore.getInstance().getSelectedCustomer());
            StaticStore.getInstance().setSelectedCustomer(null);

            StaticStore.getInstance().triggerSave();
        } else {
            errorMessage = "Select a customer first";
        }
    }

    /*Appeler quand l'utilisateur click dans l liste des client a gauche*/
    protected void selectCustomer(HttpServletRequest request) throws IOException {
        String id = request.getParameter("id");
        if (id != null) {
            CustomerEntry customer = StaticStore.getInstance().getCustomerById(Integer.parseInt(id));
            if (customer != null) { //si le client existe
                StaticStore.getInstance().setSelectedCustomer(customer);
            } else {
                errorMessage = "Customer not found";
            }
        } else {
            errorMessage = "Invalid parameters";
        }
    }
%>

<%!
    /*
    Verification du mot de passe

    Ce serait plus sur de hasher la valeur et de la comparer a son hash
     */
    protected boolean validateAuth(String auth) {
        return auth.equals("Ultra password");
    }

    /*
     *  Verifie si on a deja un cookie de login
     * */
    protected boolean checkAuth(HttpServletRequest request) {
        try {
            return validateAuth((String) ObjectEncoder.fromBase64(getCookieValue(request.getCookies(), "AUTH", "")));
        } catch (IOException e) {
            return false;
        } catch (ClassNotFoundException e) {
            return false;
        }
    }

    /*Ecrit le cookie de login*/
    protected void writeAuth(HttpServletResponse response, String value) throws IOException {
        response.addCookie(new Cookie("AUTH", ObjectEncoder.toBase64(value)));
    }

    /*Supprime le cookie de login pour la fonction logout*/
    protected void removeAuth(HttpServletResponse response) throws IOException {
        response.addCookie(new Cookie("AUTH", ""));
    }
%>

<%
            /*
             * On commence par mettre la jour la lsite des clients
             *
             *
             */
            StaticStore.LoadCustomerStore();

            String mode = request.getParameter("mode");

            /*Verifie si on est authentifie*/
            boolean wrongPassword = false;
            boolean authOk = checkAuth(request);
            if (!authOk) {
                String auth = request.getParameter("auth");
                if (auth != null) {
                    if (validateAuth(auth)) {
                        writeAuth(response, auth);
                        authOk = true;
                    } else {
                        wrongPassword = true;
                    }
                }
            }

            /*Si on ne l'est pas on affiche la page de login*/
            if (!authOk) {
%>
<html>
    <head>
        <link rel="stylesheet" href="style.css" type="text/css">
        <title>3D-SR1 License Manager</title>
        <meta http-equiv="Content-Type" content="text/html; charset=UTF-8">
    </head>
    <body>
        <div align="center">
            <a href="http://www.3d-sr1.com"><img style="border:none" src="Logo.jpg" alt="Logo"></a>
                <% if (wrongPassword) {%>
            <br>
            <span style="border: solid red; background: pink; color: red; padding: 10px;">ERROR : Invalid password</span>
            <br>
            <br>
            <% }%>
            <form method="post" action="" enctype="x-www-form-urlencoded">
                <table style="width: 30%" style="border: 0;">
                    <tr>
                        <td>
                            Please authentify yourself
                        </td>
                        <td rowspan="2">
                            <input type="image" src="Arrow-64.png" style="border:0;background-color:transparent;">
                        </td>
                    </tr>
                    <tr>
                        <td>
                            <input type="password" value="" name="auth">
                        </td>
                    </tr>
                </table>
            </form>
        </div>
    </body>
</html>
<%
            } else {
                /*Sinon on affiche la page d'admin*/
                StaticStore.lock();
                try {
%>
<html>
    <head>
        <link rel="stylesheet" href="style.css" type="text/css">
        <title>3D-SR1 License Manager</title>
        <meta http-equiv="Content-Type" content="text/html; charset=UTF-8">
    </head>
    <body>
        <%
                            /*Traite une commande si il y en a eu une*/
                            if (mode != null) {
                                /* Ajout d'un client */
                                if (mode.equals("addCustomer")) {
                                    addCustomer(request);
                                }

                                /*Permet de changer le nombre de licences d'un client*/
                                if (mode.equals("updateCustomer")) {
                                    updateCustomer(request);
                                }

                                if (mode.equals("removeCustomer")) {
                                    removeCustomer(request);
                                }

                                if (mode.equals("selectCustomer")) {
                                    selectCustomer(request);
                                }

                                if (mode.equals("logout")) {
                                    removeAuth(response);
                                    out.print("<script language=\"javascript\">document.location.href=\"?mode=\"</script>");
                                }
                            }

        %>
        <div  align = "center">
            <table style="border: none">
                <tr style="border: none">
                    <td style="border: none;width:30%"></td>
                    <td style="border: none">
                        <a href="http://www.3d-sr1.com"><img style="border: none" src="Logo.jpg" alt="Logo"></a>
                    </td>
                    <td style="border: none;width:30%"><a href="?mode=logout">Logout</a></td>
                </tr>
            </table>
            <% if (!errorMessage.equals("")) {%>
            <br>
            <span style="border: solid red; background: pink; color: red; padding: 10px;">ERROR : <% out.print(errorMessage);%></span>
            <br>
            <br>
            <%
                                    errorMessage = "";
                                }
            %>
            <table style="width:100%">
                <thead>
                    <tr>
                        <th style="width:25%">Clients</th>
                        <th style="width:75%">License</th>
                    </tr>
                </thead>

                <tr style="height:10%">
                    <td style="width : 25%">
                        <table style="border: none">
                            <tr style="border: none">
                                <td style="width:50%;border: none;">
                                    <form method="get" action="" enctype="x-www-form-urlencoded">
                                        <input type="hidden" name="mode" value="addCustomer">
                                        <table>
                                            <tr>
                                                <td>Name</td>
                                                <td rowspan="2">
                                                    <input type="image" src="More-64.png" style="border:0;background-color:transparent;">
                                                </td>
                                                <td rowspan="2" style="border: medium solid #6495ed;"><a href="?mode=removeCustomer"><img style="border: none" src="Cross-64.png" alt="Delete selected customer"></a></td>
                                            </tr>
                                            <tr>
                                                <td><input style="width:100%" name="name" value=""></td>
                                            </tr>
                                        </table>
                                    </form>
                                </td>

                            </tr>
                        </table>

                    </td>
                    <td style="width:75%">
                        <form method="get" action="" enctype="x-www-form-urlencoded">
                            <% if (StaticStore.getInstance().getSelectedCustomer() != null) {%>
                            <input type="hidden" name="mode" value="updateCustomer">
                            <input type="hidden" name="id" value="<%out.print(StaticStore.getInstance().getSelectedCustomer().getId());%>">
                            <%}%>
                            <table style="border: none">
                                <% if (StaticStore.getInstance().getSelectedCustomer() != null) {%>
                                <thead>
                                    <tr>
                                        <th style="width:30%">Name</th>
                                        <th style="width:20%">Number of license</th>
                                        <th style="width:30%">Mac Address</th>
                                        <th style="width:20%">Update</th>
                                    </tr>
                                </thead>
                                <tr>
                                    <td>
                                        <input style="width:100%" name="name" value="<%out.print(HTMLEncode(StaticStore.getInstance().getSelectedCustomer().getName()));%>">
                                    </td>
                                    <td>
                                        <input style="width:100%" name="number" value="<%out.print(StaticStore.getInstance().getSelectedCustomer().getLicenses());%>">
                                    <td><input style="width:100%" name="mac" value="<%out.print(HTMLEncode(StaticStore.getInstance().getSelectedCustomer().getMacAddress()));%>"></td>
                                    <td rowspan="3">
                                        <input type="image" src="Arrow-64.png" style="border:0;background-color:transparent;">
                                    </td>
                                </tr>
                                <tr>
                                    <th  colspan="3">Expiry Date</th>
                                </tr>
                                <tr>
                                    <td>
                                        Year&nbsp;
                                        <select name="year">
                                            <%
                                                 DateContainer now = new DateContainer(Calendar.getInstance());
                                                 for (int year = now.getYear(); year < now.getYear() + 100; year++) {
                                            %>
                                            <option value="<%out.print(year);%>" <%out.print(year == StaticStore.getInstance().getSelectedCustomer().getExpiry().getYear() ? "selected" : "");%>>
                                                <%out.print(year);%>
                                            </option>
                                            <% }%>
                                        </select>
                                    </td>
                                    <td>
                                        Month&nbsp;<select name="month">
                                            <option value="0" <%out.print(0 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>January</option>
                                            <option value="1" <%out.print(1 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>February</option>
                                            <option value="2" <%out.print(2 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>March</option>
                                            <option value="3" <%out.print(3 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>April</option>
                                            <option value="4" <%out.print(4 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>May</option>
                                            <option value="5" <%out.print(5 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>June</option>
                                            <option value="6" <%out.print(6 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>July</option>
                                            <option value="7" <%out.print(7 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>August</option>
                                            <option value="8" <%out.print(8 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>September</option>
                                            <option value="9" <%out.print(9 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>October</option>
                                            <option value="10" <%out.print(10 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>November</option>
                                            <option value="11" <%out.print(11 == StaticStore.getInstance().getSelectedCustomer().getExpiry().getMonth() ? "selected" : "");%>>December</option>
                                        </select>
                                    </td>
                                    <td>
                                        Day&nbsp;
                                        <select name="day">
                                            <%
                                                 for (int day = 1; day < 32; day++) {
                                            %>
                                            <option value="<%out.print(day);%>" <%out.print(day == StaticStore.getInstance().getSelectedCustomer().getExpiry().getDay() ? "selected" : "");%>>
                                                <%out.print(day);%>
                                            </option>
                                            <% }%>
                                        </select>
                                    </td>
                                </tr>
                                <% } else {%>
                                <tr>
                                    <td>
                                        Please select a customer
                                    </td>
                                </tr>
                                <% }%>
                            </table>
                        </form>
                    </td>
                </tr>

                <tr>
                    <td style="width : 25%">
                        <div class="listdiv">
                            <table style="border: none">
                                <% for (CustomerEntry customer : StaticStore.getInstance().getCustomers()) {%>
                                <tr>
                                    <td class="<%out.print(StaticStore.getInstance().getSelectedCustomer() == customer ? "selectedcustomer" : "customer");%>" style="border-left: none; border-right: none;">
                                        <a class="customer" href="?mode=selectCustomer&id=<% out.print(customer.getId());%>"><%out.print(HTMLEncode(customer.getName()));%></a>
                                    </td>
                                </tr>
                                <% }%>
                            </table>
                        </div>
                    </td>
                    <td style="width:75%">
                        <div class="listdiv">
                            <table style="border: none">
                                <% if (StaticStore.getInstance().getSelectedCustomer() != null) {%>
                                <tr style="border: none">
                                    <td style="border: none">
                                        <br>
                                        <div align="center">
                                            License code
                                        </div>
                                        <br>
                                        <div align="center">

                                            <textarea cols="" rows="10"  name="license" readonly><%
                                                 out.print(HTMLEncode(StaticStore.getInstance().getSelectedCustomer().getLicenseCode()));
                                                %></textarea>
                                        </div>
                                        <br>
                                    </td>
                                </tr>
                                <%                                   // }
                                 } else {
                                %>
                                <tr>
                                    <td>
                                        Please select a customer
                                    </td>
                                </tr>
                                <% }%>
                            </table>
                        </div>
                    </td>
                </tr>
            </table>
        </div>

    </body>
</html>
<%
                } finally {
                    StaticStore.unlock();
                }
            }
%>

