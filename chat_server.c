
#include <stdio.h>
#include <stdlib.h>
#include "udp.h"
#include <ctype.h>
// ctype.h is a library that classifies/modies char type variables

/*
gcc chat_server.c -o chat_server -> compile to an executable

./chat_server & -> execute as a background process (it will print a PID to terminate it)

kill 63553 -> kills background process (where 63553 is an example of a PID)
*/

int main(int argc, char *argv[])
{

    // This function opens a UDP socket,
    // binding it to all IP interfaces of this machine,
    // and port number SERVER_PORT
    // (See details of the function in udp.h)
    int sd = udp_socket_open(SERVER_PORT);

    assert(sd > -1);

    // Server main loop
    while (1) 
    {
        // Storage for request and response messages
        char client_request[BUFFER_SIZE], server_response[BUFFER_SIZE];

        // Demo code (remove later)
        printf("Server is listening on port %d\n", SERVER_PORT);

        // Variable to store incoming client's IP address and port
        struct sockaddr_in client_address;
        char client_ip[IPV4IPLEN];
    
        // This function reads incoming client request from
        // the socket at sd.
        // (See details of the function in udp.h)
        int rc = udp_socket_read(sd, &client_address, client_request, BUFFER_SIZE);

        // Successfully received an incoming request
        // Prepare to write back after saving the client's request
        if (rc > 0)
        {
            // in case client sends a non-null-terminated-string (or one that exceeds buffer_size)
            client_request[(rc < BUFFER_SIZE) ? rc : BUFFER_SIZE - 1] = '\0';

            // Extract IP address of the client to client_ip
            inet_ntop(AF_INET, &client_address.sin_addr, client_ip, sizeof client_ip);

            int notlower = -1, notupper = -1;
            for (int i = 0; client_request[i] != '\0'; i++)
            {
                if (isupper(client_request[i])) notlower = 1;
                else if (islower(client_request[i])) notupper = 1;
            }

            if (notlower == 1 && notupper == 1){
                snprintf(server_response, sizeof(server_response), "Hi, the server has received: %s in mixed case, and the client IP is: %s.\n", client_request, client_ip);
            }
            else if (notlower == 1){
                snprintf(server_response, sizeof(server_response), "Hi, the server has received: %s in upper case, and the client IP is: %s.\n", client_request, client_ip);
            }
            else if (notupper == 1){
                snprintf(server_response, sizeof(server_response), "Hi, the server has received: %s in lower case, and the client IP is: %s.\n", client_request, client_ip);
            }
            else{
                snprintf(server_response, sizeof(server_response), "Hi, the server has received: %s in special characters, and the client IP is: %s.\n", client_request, client_ip);
            }

        
            // This function writes back to the incoming client,
            // whose address is now available in client_address, 
            // through the socket at sd.
            // (See details of the function in udp.h)
            rc = udp_socket_write(sd, &client_address, server_response, BUFFER_SIZE);

            // Demo code (remove later)
            printf("Request served...\n");
        }
    }

    return 0;
}