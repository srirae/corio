#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <chrono>
#include <vector>
#include <algorithm>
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

    const int TOTAL_PACKETS = 1000;
    std::vector<double> rtt_samples;
    rtt_samples.reserve(TOTAL_PACKETS);

    debris_coord pkt = {0.0f, 0.0f, 0.0f};
    debris_coord recv_pkt = {0.0f, 0.0f, 0.0f};
    socklen_t addr_len = sizeof(peer_addr);

    for (int i = 0; i < TOTAL_PACKETS; ++i) {
        pkt.x += 0.1f;
        pkt.y += 0.05f;
        pkt.z += 0.02f;

        auto t_start = std::chrono::steady_clock::now();
        send_coord(udp_client_socket, peer_addr, pkt);

        int bytes_received = recvfrom(udp_client_socket, &recv_pkt, sizeof(recv_pkt), 0, (struct sockaddr*)&peer_addr, &addr_len);
        auto t_end = std::chrono::steady_clock::now();

        if (bytes_received < 0) {
            std::perror("recvfrom failed");
            continue;
        }

        double rtt_ms = std::chrono::duration<double, std::milli>(t_end - t_start).count();
        rtt_samples.push_back(rtt_ms);

        if (i % 100 == 0) {
            std::printf("Sent [%d]: (%.2f, %.2f, %.2f) | RTT: %.3f ms\n", i, pkt.x, pkt.y, pkt.z, rtt_ms);
        }
    }

    if (!rtt_samples.empty()) {
        std::sort(rtt_samples.begin(), rtt_samples.end());
        size_t n = rtt_samples.size();
        double p50 = rtt_samples[n * 50 / 100];
        double p95 = rtt_samples[n * 95 / 100];
        double p99 = rtt_samples[n * 99 / 100];
        std::printf("\nBenchmark (%zu/%d received):\n", n, TOTAL_PACKETS);
        std::printf("p50: %.3f ms | p95: %.3f ms | p99: %.3f ms\n", p50, p95, p99);
    }

    close(udp_client_socket);
    return EXIT_SUCCESS;
}
