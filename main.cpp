#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <sys/socket.h>

using namespace std;

const int BUFFER_SIZE = 65536;

int main() {
    int sock_raw = socket(AF_INET, SOCK_RAW, IPPROTO_UDP);
    if (sock_raw < 0) {
        perror("Socket creation failed");
        return 1;
    }

    cout << "Socket created. Waiting for UDP packets..." << endl;

    char buffer[BUFFER_SIZE];

    while (true) {
        ssize_t data_size = recv(sock_raw, buffer, BUFFER_SIZE, 0);
        if (data_size < 0) {
            perror("Recv failed");
            break;
        }

        struct iphdr* ip_header = (struct iphdr*) buffer;

        if (ip_header->protocol == 17) {
            struct sockaddr_in src{}, dst{};
            src.sin_addr.s_addr = ip_header->saddr;
            dst.sin_addr.s_addr = ip_header->daddr;

            cout << "\n📦 New UDP packet" << endl;
            cout << "From: " << inet_ntoa(src.sin_addr)
                 << " → To:" << inet_ntoa(dst.sin_addr) << endl;

            int ip_header_len = ip_header->ihl * 4; 
            struct udphdr* udp_header = (struct udphdr*)(buffer + ip_header_len);

            cout << "Sender port      : " << ntohs(udp_header->source) << endl;
            cout << "Receiver port    : " << ntohs(udp_header->dest) << endl;
            cout << "UDP packet length:" << ntohs(udp_header->len) << " byte" << endl;

            int udp_header_len = sizeof(struct udphdr);
            char* data = buffer + ip_header_len + udp_header_len;
            int data_len = data_size - ip_header_len - udp_header_len;

            if (data_len > 0) {
                cout << "Payload (" << data_len << " byte): ";
                for (int i = 0; i < data_len; ++i) {
                    cout << data[i];
                }
                cout << endl;
            } else {
                cout << "No data (payload empty)." << endl;
            }
        }
    }

    close(sock_raw);
    return 0;
}
