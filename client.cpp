#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    sockaddr_in addr{};
    addr.sin_family = AF_INET;  
    addr.sin_port = htons(8082);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
    
    if(connect(sockfd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Ошибка подключения к серверу" << endl;
        return -1;
    }
    
    cout << "Подключено к серверу" << endl;
    
    char buffer[1024] = {0};
    
    while(true) {
        string user_message;
        cout << "Введите сообщение для сервера: ";
        getline(cin, user_message);
        write(sockfd, user_message.c_str(), user_message.length());
        
        int bytes = read(sockfd, buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            cout << "Ответ сервера: " << buffer << endl;
        }
    }
    
    close(sockfd);
    return 0;
}