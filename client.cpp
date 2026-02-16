// UDP Event Alert Client
#include <iostream>     
#include <string>        
#include <cstring>       
#include <winsock2.h>    

#pragma comment(lib, "ws2_32.lib")

const int PORT = 8080;
const int BUFFER_SIZE = 1024;

void printMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "   UDP Event Alert Client" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "  1. Send Birthday Alert" << std::endl;
    std::cout << "  2. Send Reminder" << std::endl;
    std::cout << "  3. Check Server Status" << std::endl;
    std::cout << "  4. Send Countdown" << std::endl;
    std::cout << "  5. Shutdown Server" << std::endl;
    std::cout << "  6. Exit Client" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "  Choose an option: ";
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed." << std::endl;
        WSACleanup();
        return 1;
    }
    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");  

    int timeout = 5000;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, 
               (const char*)&timeout, sizeof(timeout));

    char buffer[BUFFER_SIZE];
    int serverAddrLen = sizeof(serverAddr);
    bool running = true;

    while (running) {
        printMenu();

        int choice;
        std::cin >> choice;
        std::cin.ignore(); 

        std::string message;

        switch (choice) {
            case 1: {
                std::string name;
                int month, day;
                std::cout << "  Enter name: ";
                std::getline(std::cin, name);
                std::cout << "  Enter birth month (1-12): ";
                std::cin >> month;
                std::cout << "  Enter birth day (1-31): ";
                std::cin >> day;
                message = "BIRTHDAY|" + name + "," + std::to_string(month) 
                          + "," + std::to_string(day);
                break;
            }
            case 2: {
                int hour;
                std::string reminderText;
                std::cout << "  Enter hour to trigger (0-23): ";
                std::cin >> hour;
                std::cin.ignore();
                std::cout << "  Enter reminder message: ";
                std::getline(std::cin, reminderText);
                message = "REMINDER|" + std::to_string(hour) + "," + reminderText;
                break;
            }
            case 3: {
                message = "STATUS|check";
                break;
            }
            case 4: {
                std::string eventName;
                int month, day;
                std::cout << "  Enter event name: ";
                std::getline(std::cin, eventName);
                std::cout << "  Enter month (1-12): ";
                std::cin >> month;
                std::cout << "  Enter day (1-31): ";
                std::cin >> day;
                message = "COUNTDOWN|" + eventName + "," + std::to_string(month) 
                          + "," + std::to_string(day);
                break;
            }
            case 5: {
                message = "SHUTDOWN";
                running = false;
                break;
            }
            case 6: {
                std::cout << "\n  Client disconnected." << std::endl;
                running = false;
                continue;
            }
            default: {
                std::cout << "\n  Invalid option. Try again." << std::endl;
                continue;
            }
        }

        std::cout << "\n  [SENDING] " << message << std::endl;
        sendto(clientSocket, message.c_str(), message.length(), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));

        memset(buffer, 0, BUFFER_SIZE);
        int bytesReceived = recvfrom(clientSocket, buffer, BUFFER_SIZE - 1, 0,
                                      (sockaddr*)&serverAddr, &serverAddrLen);

        if (bytesReceived == SOCKET_ERROR) {
            std::cout << "  [ERROR] No response from server. Is it running?" << std::endl;
        } else {
            buffer[bytesReceived] = '\0';
            std::cout << "  " << buffer << std::endl;
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    std::cout << "  Client closed." << std::endl;
    return 0;
}
