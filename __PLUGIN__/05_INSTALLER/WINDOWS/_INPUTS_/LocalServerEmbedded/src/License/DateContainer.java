/*
 * To change this template, choose Tools | Templates
 * and open the template in the editor.
 */

package License;

import Encoding.ByteArrayInputDecoder;
import Encoding.ByteArrayOutputEncoder;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.Serializable;
import java.util.Calendar;

/**
 * Cette classe sert a stocker un date dans la cle de licence et a comaprer facilement les dates
 * @author guyk
 */
public class DateContainer implements Serializable {

    /**
     * Nombre d'annees
     */
    protected int year;

    /**
     * Retourne le nombre d'annees
     * @return
     */
    public int getYear() {
        return year;
    }

    /**
     * Affecte le nombre d'annees
     * @param year
     */
    public void setYear(int year) {
        this.year = year;
    }

    /**
     * Nombre de mois
     */
    protected int month;

    /**
     * Retourne le nombre de mois
     * @return
     */
    public int getMonth() {
        return month;
    }

    /**
     * Affecte le nombre de mois
     * @param month
     */
    public void setMonth(int month) {
        this.month = month;
    }

    /**
     * Nombre de jour
     */
    protected int day;

    /**
     * Retourne le nombre de jour
     * @return
     */
    public int getDay() {
        return day;
    }

    /**
     * Affecte le nombre de jours
     * @param day
     */
    public void setDay(int day) {
        this.day = day;
    }
    
    /**
     * Transforme cet object en un objet Calendar
     * @return
     */
    public Calendar toCalendar() {
        Calendar result = Calendar.getInstance();
        
        result.set(year, month, day);
        
        return result;
    }

    /**
     * Retourne true si cet object est avant l'object passe en parametre
     * @param o
     * @return
     */
    public boolean isBefore(DateContainer o) {
        if (year > o.year)
            return false;

        if (year < o.year)
            return true;

        if (month > o.month)
            return false;

        if (month < o.month)
            return true;

        return day <= o.day;
    }

    /**
     * Retourne cet object sous forme de tableau d'octets
     * Utilsie pour l'envoyer dans le code de licence
     * @return
     * @throws IOException
     */
    public byte[] toByteArray() throws IOException {
        ByteArrayOutputStream array = new ByteArrayOutputEncoder();
        ObjectOutputStream obj = new ObjectOutputStream(array);

        obj.writeInt(year);
        obj.writeInt(month);
        obj.writeInt(day);

        obj.flush();

        return array.toByteArray();
    }

    /**
     * Cree un DateContainer a partir d'un calendar
     * @param c
     */
    public DateContainer(Calendar c) {
        this.year = c.get(Calendar.YEAR);
        this.month = c.get(Calendar.MONTH);
        this.day = c.get(Calendar.DATE);
    }

    /**
     * Cree un DateContainer
     * @param year
     * @param month
     * @param day
     */
    public DateContainer(int year, int month, int day) {
        this.year = year;
        this.month = month;
        this.day = day;
    }

    /**
     * Cree un DateContainer a partir d'un tableau d'octets
     * @param b
     * @throws IOException
     */
    public DateContainer(byte[] b) throws IOException {
        ByteArrayInputStream array = new ByteArrayInputDecoder(b);
        ObjectInputStream obj = new ObjectInputStream(array);

        year = obj.readInt();
        month = obj.readInt();
        day = obj.readInt();
    }
}
