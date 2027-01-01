#include <cstdio>
#include <cstdlib>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <cerrno>

const int SOCKET_ERROR = -1;
const int RCV_TIMEOUT_MS = 500;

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

    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = RCV_TIMEOUT_MS * 1000;
    check(setsockopt(udp_server_socket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)), "Failed to set SO_RCVTIMEO");

    struct sockaddr_in my_addr = {0};
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY;
    my_addr.sin_port = htons(my_port);

    check(bind(udp_server_socket, (struct sockaddr*)&my_addr, sizeof(my_addr)), "Binding FAILED");
    std::printf("UDP Server listening on port %d (watchdog: %d ms)...\n", my_port, RCV_TIMEOUT_MS);

    CoordPacket pkt;
    bool is_tracking = false;

    while (true) {
        struct sockaddr_in peer_addr = {0};
        socklen_t peer_addr_len = sizeof(peer_addr);

        int bytes_received = recvfrom(udp_server_socket, &pkt, sizeof(pkt), 0, (struct sockaddr*)&peer_addr, &peer_addr_len);
        if (bytes_received == sizeof(pkt)) {
            if (!is_tracking) {
                is_tracking = true;
                std::printf("STATE: TRK\n");
                std::fflush(stdout);
            }
            sendto(udp_server_socket, &pkt, sizeof(pkt), 0, (struct sockaddr*)&peer_addr, peer_addr_len);
        } else if (bytes_received < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            if (is_tracking) {
                is_tracking = false;
                std::printf("STATE: HOLD\n");
                std::fflush(stdout);
            }
        }
    }

    close(udp_server_socket);
    return EXIT_SUCCESS;
}
