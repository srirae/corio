#include <cstdio>
#include <cstdlib>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
const int BUFFER_SIZE = 1024;
const int SOCKET_ERROR = -1;
int check(int exp, const char *msg){
    if (exp == SOCKET_ERROR){
        perror(msg);
        exit(EXIT_FAILURE);
    }
    return exp;
}
int main(int argc, char **argv){
    if (argc != 2){
        std::printf("Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int my_port = atoi(argv[1]);
    int udp_server_socket;
    struct sockaddr_in peer_addr = {0};
    struct sockaddr_in my_addr = {0};
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = INADDR_ANY;
    my_addr.sin_port = htons(my_port);

    char buffer[BUFFER_SIZE];

    if ((udp_server_socket = socket(AF_INET, SOCK_DGRAM, 0)) <= 0 ){
        perror("Failed to create socket!");
        return EXIT_FAILURE;
    }


}
