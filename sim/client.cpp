#include <cstdio>
#include <cstdlib>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>

int main(int argc, char * argv[]){
    if (argc != 4){
        printf("Usage: %s <peer_ip> <pper_port> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }
    //Making variables for the receiver's data
    const char * peer_ip = argv[1];
    int peer_port = atoi(argv[2]);
    const char * message = argv[3];

    struct sockaddr_in peer_addr = {0};
    peer_addr.sin_family = AF_INET;
    peer_addr.sin_port = htons(peer_port);

    if (inet_pton(AF_INET, peer_ip, (&peer_addr.sin_addr)) <=0){
        std::perror("Something is wrong with the IP Address");

    }
    int udp_client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_client_socket < 0){
        std::perror("Sorry could not create the socket.");
        return EXIT_FAILURE;
    }

    if (sendto(udp_client_socket, message, strlen(message), 0, (struct sockaddr *)&peer_addr, sizeof(peer_addr)) < 0 ){
               std::printf("Failed to send message to %s", peer_ip );
               std::perror("");
               close(udp_client_socket);
               return EXIT_FAILURE;
    } else{
        std::printf("Sent \%s to \%s:%d\n", message, peer_ip, peer_port);
        close(udp_client_socket);
    }

}
