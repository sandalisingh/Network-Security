#include <iostream>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

using namespace std;

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    int PORT = 8080;
    char buffer[1024];

    // 1. Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cout << "Socket creation failed\n";
        return 1;
    }

    // 2. Define server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IP address (127.0.0.1 → localhost)
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // 3. Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        cout << "Connection failed\n";
        return 1;
    }

    cout << "Connected to server\n";

    // 4. Fork process for full duplex communication
    if (fork() == 0) {
        // Child process → RECEIVES messages from server
        while (true) {
            memset(buffer, 0, sizeof(buffer));

            int bytes = read(sock, buffer, sizeof(buffer));
            if (bytes <= 0) {
                cout << "Server disconnected\n";
                break;
            }

            cout << "Server: " << buffer << endl;
        }
    } else {
        // Parent process → SENDS messages to server
        while (true) {
            memset(buffer, 0, sizeof(buffer));

            cin.getline(buffer, 1024);  // Take input from user
            send(sock, buffer, strlen(buffer), 0);
        }
    }

    // 5. Close socket
    close(sock);

    return 0;
}