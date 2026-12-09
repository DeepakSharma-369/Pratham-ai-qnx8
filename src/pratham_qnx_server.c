/*
 * PRATHAM AI v2.0 - QNX Neutrino RTOS 8.0 Embedded Kiosk Web Server
 * Author: Deepak Sharma (Yamuna Nagar, Haryana)
 * License: MIT
 *
 * Compiles natively on QNX SDP 8.0 using qcc (-lsocket) and serves
 * the offline-capable Voice-Guided Grade-1 FLN Learning App on port 8080.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#ifdef __QNX__
#include <sys/neutrino.h>
#include <sys/syspage.h>
#endif

#define PORT 8080
#define BUFFER_SIZE 8192
#define WEB_ROOT "src/web/index.html"


void log_qnx_system_info(void) {
#ifdef __QNX__
    printf("[QNX 8.0 RTOS] Running natively on QNX Neutrino Microkernel.\n");
    printf("[QNX 8.0 RTOS] System Page CPU Count: %d\n", _syspage_ptr->num_cpu);
#else
    printf("[POSIX Host] Running in POSIX compatibility mode.\n");
#endif
}

void send_html_response(int client_fd) {
    FILE *fp = fopen(WEB_ROOT, "rb");
    if (!fp) {
        const char *not_found =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 32\r\n\r\n"
            "Error: web/index.html not found.";
        send(client_fd, not_found, strlen(not_found), 0);
        return;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char header[512];
    int header_len = snprintf(header, sizeof(header),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Content-Length: %ld\r\n"
        "Connection: close\r\n\r\n",
        file_size);

    send(client_fd, header, header_len, 0);

    char file_buf[BUFFER_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(file_buf, 1, sizeof(file_buf), fp)) > 0) {
        send(client_fd, file_buf, bytes_read, 0);
    }

    fclose(fp);
}

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char req_buf[2048];
    int opt = 1;

    printf("====================================================\n");
    printf("  PRATHAM AI v2.0 - Grade-1 FLN Kiosk for QNX 8.0\n");
    printf("====================================================\n");
    log_qnx_system_info();

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    if (listen(server_fd, 10) < 0) {
        perror("Listen failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    printf("[READY] PRATHAM AI FLN Server listening on http://0.0.0:%d\n", PORT);
    printf("[INFO] Open QNX Browser / Kiosk UI to start Grade-1 FLN exercises.\n");

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd < 0) {
            continue;
        }

        ssize_t received = recv(client_fd, req_buf, sizeof(req_buf) - 1, 0);
        if (received > 0) {
            req_buf[received] = '\0';
            if (strncmp(req_buf, "GET /health", 11) == 0) {
                const char *health =
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: application/json\r\n"
                    "Content-Length: 43\r\n\r\n"
                    "{\"status\":\"ok\",\"os\":\"QNX Neutrino RTOS 8.0\"}";
                send(client_fd, health, strlen(health), 0);
            } else {
                send_html_response(client_fd);
            }
        }
        close(client_fd);
    }

    close(server_fd);
    return EXIT_SUCCESS;
}
