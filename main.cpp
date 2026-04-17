#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <filesystem>

#define PORT 8080
#define BUFFER_SIZE 4096

void send_response(int client_socket, const std::string& status, const std::string& content_type, const std::string& body) {
    std::ostringstream response;
    response << "HTTP/1.1 " << status << "\r\n";
    response << "Content-Type: " << content_type << "\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Connection: close\r\n";
    response << "\r\n";
    response << body;
    
    send(client_socket, response.str().c_str(), response.str().size(), 0);
}

void serve_static_file(int client_socket, const std::string& filepath) {
    std::ifstream file("." + filepath, std::ios::binary);
    if (!file.is_open()) {
        std::string not_found = "<html><body><h1>404 Not Found</h1></body></html>";
        send_response(client_socket, "404 Not Found", "text/html", not_found);
        return;
    }
    
    std::ostringstream content;
    content << file.rdbuf();
    
    std::string content_type = "text/html";
    if (filepath.ends_with(".css")) content_type = "text/css";
    else if (filepath.ends_with(".js")) content_type = "application/javascript";
    else if (filepath.ends_with(".png")) content_type = "image/png";
    
    send_response(client_socket, "200 OK", content_type, content.str());
}

void handle_request(int client_socket, const std::string& request) {
    std::istringstream request_stream(request);
    std::string method, path, version;
    request_stream >> method >> path >> version;
    
    std::cout << "Request: " << method << " " << path << std::endl;
    
    if (method == "GET") {
        if (path == "/" || path == "/index.html") {
            std::string html = "<html><body><h1>Hello from C++ HTTP Server!</h1><p>It works!</p></body></html>";
            send_response(client_socket, "200 OK", "text/html", html);
        } else {
            serve_static_file(client_socket, path);
        }
    } else {
        std::string body = "<html><body><h1>405 Method Not Allowed</h1></body></html>";
        send_response(client_socket, "405 Method Not Allowed", "text/html", body);
    }
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);
    
    std::cout << "HTTP сервер запущен на порту " << PORT << std::endl;
    
    while (true) {
        client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        read(client_socket, buffer, BUFFER_SIZE);
        handle_request(client_socket, std::string(buffer));
        close(client_socket);
        memset(buffer, 0, BUFFER_SIZE);
    }
    
    return 0;
}