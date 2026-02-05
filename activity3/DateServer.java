import java.net.*;
import java.io.*;

public class DateServer {
    public static void main(String[] args) {
        System.out.println("DateServer started. Waiting for clients...");

        try (ServerSocket sock = new ServerSocket(6013)) {

            while (true) {
                Socket client = sock.accept();

                // Message when client connects
                System.out.println(
                    "Client connected from " + client.getInetAddress()
                );

                PrintWriter pout =
                    new PrintWriter(client.getOutputStream(), true);

                // Send date
                pout.println(new java.util.Date().toString());

                // Close connection
                client.close();

                System.out.println("Client served and disconnected.\n");
            }

        } catch (IOException ioe) {
            System.err.println("Server error: " + ioe);
        }
    }
}
