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
 *
 * @author guyk
 */
public class DateContainer implements Serializable {

    /**
     * Annees
     */
    protected int year;

    /**
     *
     * @return
     */
    public int getYear() {
        return year;
    }

    /**
     *
     * @param year
     */
    public void setYear(int year) {
        this.year = year;
    }

    /**
     * Mois
     */
    protected int month;

    /**
     *
     * @return
     */
    public int getMonth() {
        return month;
    }

    /**
     * 
     * @param month
     */
    public void setMonth(int month) {
        this.month = month;
    }

    /**
     * Jours
     */
    protected int day;

    /**
     *
     * @return
     */
    public int getDay() {
        return day;
    }

    /**
     *
     * @param day
     */
    public void setDay(int day) {
        this.day = day;
    }
    
    /**
     * Transforme cet object en un object Calendar
     * @return
     */
    public Calendar toCalendar() {
        Calendar result = Calendar.getInstance();
        
        result.set(year, month, day);
        
        return result;
    }

    /**
     * Retourne true si on est avant la date passe en parametre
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
     * Renvoi cette date sous forme de tbleau d'octets, utilisé pour mettre cette date dans le code de licence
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
     * Cree une date a partir d'un Calendar
     * @param c
     */
    public DateContainer(Calendar c) {
        this.year = c.get(Calendar.YEAR);
        this.month = c.get(Calendar.MONTH);
        this.day = c.get(Calendar.DATE);
    }

    /**
     * Cree une date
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
     * Cree cette calsse a partir d'un tableau d'octets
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
