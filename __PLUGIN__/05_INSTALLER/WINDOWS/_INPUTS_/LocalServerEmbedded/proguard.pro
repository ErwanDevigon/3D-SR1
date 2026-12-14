-injars dist\LocalServerEmbedded.jar
-outjars dist\LocalServerEmbedded_out.jar
-libraryjars dist\lib
-libraryjars "..\JAVASERVICE\jdk1.6.0_21\jre\lib\rt.jar"
-libraryjars "..\JAVASERVICE\jdk1.6.0_21\jre\lib\jce.jar"
-keep public class Server.Main {
    public static void main(java.lang.String[]);
}

