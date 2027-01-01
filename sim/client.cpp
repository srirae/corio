#include <cstdio>
#include <cstdlib>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <chrono>
#include <thread>

struct debris_coord {
    float x;
    float y;
    float z;
};

void send_coord(int sock, const struct sockaddr_in& peer_addr, const debris_coord& pkt) {
    sendto(sock, &pkt, sizeof(pkt), 0, (struct sockaddr*)&peer_addr, sizeof(peer_addr));
}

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

    struct sockaddr_in viz_addr = {0};
    viz_addr.sin_family = AF_INET;
    viz_addr.sin_port = htons(5001);
    inet_pton(AF_INET, "127.0.0.1", &viz_addr.sin_addr);

    debris_coord pkt = {0.0f, 0.0f, 0.0f};
    const float target_x = 4.5f, target_y = 0.8f, target_z = 1.0f;

    int i = 0;
    while (true) {

        pkt.x += (target_x - pkt.x) * 0.02f;
        pkt.y += (target_y - pkt.y) * 0.02f;
        pkt.z += (target_z - pkt.z) * 0.02f;

        send_coord(udp_client_socket, peer_addr, pkt);
        send_coord(udp_client_socket, viz_addr, pkt);
        std::printf("Sent [%d]: (%.2f, %.2f, %.2f)\n", i++, pkt.x, pkt.y, pkt.z);
        std::fflush(stdout);

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    close(udp_client_socket);
    return EXIT_SUCCESS;
}
