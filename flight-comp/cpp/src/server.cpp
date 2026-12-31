#include <cstdio>
#include <cstdlib>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>

const int SOCKET_ERROR = -1;
const float rcv_timeout = 250;

struct CoordPacket {
    float x;
    float y;
    float z;
};

int check(int exp, const char *msg) {
    if (exp == SOCKET_ERROR) {
        perror(msg);
        exit(EXIT_FAILURE);
    }
    return exp;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::printf("Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int my_port = std::atoi(argv[1]);
    int udp_server_socket = check(socket(AF_INET, SOCK_DGRAM, 0), "Failed to create socket");

    struct sockaddr_in my_addr = {0};
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY;
    my_addr.sin_port = htons(my_port);

    check(bind(udp_server_socket, (struct sockaddr*)&my_addr, sizeof(my_addr)), "Binding FAILED");
    std::printf("UDP Server listening on port %d...\n", my_port);

    CoordPacket pkt;

    while (true) {
        struct sockaddr_in peer_addr = {0};
        socklen_t peer_addr_len = sizeof(peer_addr);

        int bytes_received = recvfrom(udp_server_socket, &pkt, sizeof(pkt), 0, (struct sockaddr*)&peer_addr, &peer_addr_len);
        if (bytes_received == sizeof(pkt)) {
            sendto(udp_server_socket, &pkt, sizeof(pkt), 0, (struct sockaddr*)&peer_addr, peer_addr_len);
        }
    }

    close(udp_server_socket);
    return EXIT_SUCCESS;
}
