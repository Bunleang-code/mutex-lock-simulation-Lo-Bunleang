import java.net.*;
import java.io.*;

public class DateClient {
    public static void main(String[] args) {
        try (Socket sock = new Socket("127.0.0.1", 6013);
             BufferedReader bin =
                 new BufferedReader(
                     new InputStreamReader(sock.getInputStream()))) {

            System.out.println("Received from server: " + bin.readLine());

        } catch (IOException ioe) {
            System.err.println("Client error: " + ioe);
        }
    }
}
