#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>

const int BUFFER_SIZE = 1024;

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::printf("Usage: %s <peer_ip> <peer_port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *peer_ip = argv[1];
    int peer_port = std::atoi(argv[2]);

    struct sockaddr_in peer_addr = {0};
    peer_addr.sin_family = AF_INET;
    peer_addr.sin_port = htons(peer_port);

    if (inet_pton(AF_INET, peer_ip, &peer_addr.sin_addr) <= 0) {
        std::perror("Invalid IP Address");
        return EXIT_FAILURE;
    }

    int udp_client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_client_socket < 0) {
        std::perror("Could not create socket");
        return EXIT_FAILURE;
    }

    std::string message;
    char buffer[BUFFER_SIZE];

    std::printf("Connected to %s:%d. Type a message (or 'quit' to exit):\n", peer_ip, peer_port);

    while (true) {
        std::printf("> ");
        if (!std::getline(std::cin, message) || message == "quit") {
            break;
        }

        if (sendto(udp_client_socket, message.c_str(), message.size(), 0, (struct sockaddr*)&peer_addr, sizeof(peer_addr)) < 0) { std::perror("sendto failed");
            continue;
        }

        socklen_t addr_len = sizeof(peer_addr);
        int bytes_received = recvfrom(udp_client_socket, buffer, BUFFER_SIZE - 1, 0, (struct sockaddr*)&peer_addr, &addr_len);
        if (bytes_received < 0) {
            std::perror("recvfrom failed");
            continue;
        }

        buffer[bytes_received] = '\0';
        std::printf("Sent: %s to %s\n", buffer, inet_ntoa(peer_addr.sin_addr));
    }

    close(udp_client_socket);
    return EXIT_SUCCESS;
}
