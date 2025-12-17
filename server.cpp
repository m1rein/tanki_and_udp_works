#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

vector<vector<char>> vec = {
    {'0','0','0','0','0'},
    {'0','0','0','0','0'},
    {'0','0','0','0','0'},
    {'0','0','0','0','0'},
    {'^','0','0','0','0'}
};
string a;
int rows_1; 
int cols_1; 

void finding(){
    for(int i = 0; i < vec.size(); i++){
        for(int j = 0; j < vec[i].size(); j++){ 
            if(vec[i][j] == '^' or vec[i][j] == 'V' or 
               vec[i][j] == '<' or vec[i][j] == '>'){  
                rows_1 = i;
                cols_1 = j;
            }
        }
    }
}

void fire(){
    finding();
    if(a == "f"){
        if(vec[rows_1][cols_1] == '^'){  
            for(int i = rows_1 - 1; i >= 0; i--){ 
                if(vec[i][cols_1] == '0'){
                    vec[i][cols_1] = '*'; 
                } 
                else {
                    vec[i][cols_1] = 'X';
                    break;  
                }
            }
        }
        else if(vec[rows_1][cols_1] == 'V'){  
            for(int i = rows_1 + 1; i < vec.size(); i++){  
                if(vec[i][cols_1] == '0'){
                    vec[i][cols_1] = '*'; 
                } 
                else {
                    vec[i][cols_1] = 'X';
                    break;  
                }
            }
        }
        else if(vec[rows_1][cols_1] == '<'){ 
            for(int i = cols_1 - 1; i >= 0; i--){  
                if(vec[rows_1][i] == '0'){ 
                    vec[rows_1][i] = '*'; 
                } 
                else {
                    vec[rows_1][i] = 'X';
                    break; 
                }
            }
        }
        else if(vec[rows_1][cols_1] == '>'){ 
            for(int i = cols_1 + 1; i < vec[0].size(); i++){  
                if(vec[rows_1][i] == '0'){ 
                    vec[rows_1][i] = '*'; 
                } 
                else {
                    vec[rows_1][i] = 'X';
                    break;  
                }
            }
        }
    }
}



void tanki(){
    finding();  
    if(a == "w"){ 
        if(rows_1 > 0 ){  
            vec[rows_1 - 1][cols_1] = '^'; 
            vec[rows_1][cols_1] = '0';
        }
        
    }
    else if(a == "s"){  
        if(rows_1 < vec.size() - 1){  
            vec[rows_1 + 1][cols_1] = 'V'; 
            vec[rows_1][cols_1] = '0';
        }
    }
    else if(a == "a"){  
        if(cols_1 > 0){ 
            vec[rows_1][cols_1 - 1] = '<';  
            vec[rows_1][cols_1] = '0';
        }
    }   
    else if(a == "d"){  
        if(cols_1 < vec[0].size() - 1){ 
            vec[rows_1][cols_1 + 1] = '>';  
            vec[rows_1][cols_1] = '0';
        }
}
}

int main(){    
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr); 
    
    if(bind(sockfd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Ошибка bind" << endl;
        return -1;
    }
    
    listen(sockfd, 1);
    cout << "Сервер запущен на порту 8082" << endl;
    
    int client = accept(sockfd, nullptr, nullptr);
    cout << "Клиент подключен" << endl;
    
    char buf[1024] = {0};
    const char* reply = "OK"; 
    
    while(true){
        cout << "Введите команду (w/a/s/d/f): ";
        cin >> a;
        
        if(a == "w" or a == "s" or a == "a" or a == "d" or a == "f"){  
            tanki();
            fire();
            write(client, reply, strlen(reply));
            cout << "Текущее поле:" << endl;
            for(int i = 0; i < vec.size(); i++){
                for(int j = 0; j < vec[i].size(); j++){  
                    cout << vec[i][j] << " ";
                }
                cout << endl;
            }
        }
        else{
            int bytes = read(client, buf, sizeof(buf) - 1);
            if(bytes > 0) {
                buf[bytes] = '\0';
                cout << "Сообщение от клиента: " << buf << endl;
            }
        }
    }
    
    close(client);
    close(sockfd);
    
    return 0;
}