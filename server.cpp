// UDP Event Alert Server
#include <iostream>     
#include <string>        
#include <cstring>      
#include <ctime>        
#include <winsock2.h>   

#pragma comment(lib, "ws2_32.lib")  

const int PORT = 8080;          
const int BUFFER_SIZE = 1024;   

std::string processEvent(const std::string& message) {
    
    time_t now = time(0);
    tm* localTime = localtime(&now);
    int currentMonth = localTime->tm_mon + 1;  
    int currentDay = localTime->tm_mday;
    int currentHour = localTime->tm_hour;
    
    size_t separator = message.find('|');
    if (separator == std::string::npos) {
        return "[SERVER] Invalid format. Use: EVENT_TYPE|DATA";
    }

    std::string eventType = message.substr(0, separator);
    std::string eventData = message.substr(separator + 1);

    if (eventType == "BIRTHDAY") {
    
        size_t comma1 = eventData.find(',');
        size_t comma2 = eventData.find(',', comma1 + 1);
        
        if (comma1 == std::string::npos || comma2 == std::string::npos) {
            return "[SERVER] Birthday format: BIRTHDAY|NAME,MONTH,DAY";
        }

        std::string name = eventData.substr(0, comma1);
        int month = std::stoi(eventData.substr(comma1 + 1, comma2 - comma1 - 1));
        int day = std::stoi(eventData.substr(comma2 + 1));

        if (month == currentMonth && day == currentDay) {
            return "\n"
                   "  *  .  *  .  *  .  *  .  *  .  *\n"
                   "  .  *  .  *  .  *  .  *  .  *  .\n"
                   "  *  .  *  .  *  .  *  .  *  .  *\n"
                   "  ================================\n"
                   "    HAPPY BIRTHDAY " + name + "!\n"
                   "    Today is your special day!\n"
                   "  ================================\n"
                   "  *  .  *  .  *  .  *  .  *  .  *\n"
                   "  .  *  .  *  .  *  .  *  .  *  .\n"
                   "  *  .  *  .  *  .  *  .  *  .  *\n";
        } else {
            int daysLeft = (month - currentMonth) * 30 + (day - currentDay);
            if (daysLeft < 0) daysLeft += 365;
            return "[SERVER] " + name + "'s birthday is in approximately " 
                   + std::to_string(daysLeft) + " days.";
        }
    }
    
    else if (eventType == "REMINDER") {
        size_t comma = eventData.find(',');
        if (comma == std::string::npos) {
            return "[SERVER] Reminder format: REMINDER|HOUR,MESSAGE";
        }

        int reminderHour = std::stoi(eventData.substr(0, comma));
        std::string reminderMsg = eventData.substr(comma + 1);

        if (currentHour >= reminderHour) {
            return "[ALERT] REMINDER NOW: " + reminderMsg;
        } else {
            int hoursLeft = reminderHour - currentHour;
            return "[SERVER] Reminder set: '" + reminderMsg 
                   + "' will trigger in " + std::to_string(hoursLeft) + " hour(s).";
        }
    }


    else if (eventType == "STATUS") {
        std::string timeOfDay;
        if (currentHour < 12) timeOfDay = "morning";
        else if (currentHour < 17) timeOfDay = "afternoon";
        else timeOfDay = "evening";

        return "[SERVER] System online. Good " + timeOfDay 
               + ". Current time: " + std::to_string(currentHour) + ":"
               + (localTime->tm_min < 10 ? "0" : "") 
               + std::to_string(localTime->tm_min)
               + ". Server ready for events.";
    }


    else if (eventType == "COUNTDOWN") {

        size_t comma1 = eventData.find(',');
        size_t comma2 = eventData.find(',', comma1 + 1);

        if (comma1 == std::string::npos || comma2 == std::string::npos) {
            return "[SERVER] Countdown format: COUNTDOWN|EVENT_NAME,MONTH,DAY";
        }

        std::string eventName = eventData.substr(0, comma1);
        int month = std::stoi(eventData.substr(comma1 + 1, comma2 - comma1 - 1));
        int day = std::stoi(eventData.substr(comma2 + 1));

        if (month == currentMonth && day == currentDay) {
            return "[ALERT] TODAY IS THE DAY! " + eventName + " is happening NOW!";
        } else {
            int daysLeft = (month - currentMonth) * 30 + (day - currentDay);
            if (daysLeft < 0) daysLeft += 365;
            return "[SERVER] Countdown: " + eventName + " is in approximately " 
                   + std::to_string(daysLeft) + " days.";
        }
    }

    else {
        return "[SERVER] Unknown event type: '" + eventType 
               + "'. Supported: BIRTHDAY, REMINDER, STATUS, COUNTDOWN";
    }
}

int main() {
    // 1
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        return 1;
    }

    // 2
    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed." << std::endl;
        WSACleanup();
        return 1;
    }

    // 3
    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));  
    serverAddr.sin_family = AF_INET;              
    serverAddr.sin_addr.s_addr = INADDR_ANY;      
    serverAddr.sin_port = htons(PORT);            

    // 4
    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed." << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "========================================" << std::endl;
    std::cout << "   UDP Event Alert Server" << std::endl;
    std::cout << "   Listening on port " << PORT << std::endl;
    std::cout << "   Waiting for events..." << std::endl;
    std::cout << "========================================" << std::endl;

    // 5
    char buffer[BUFFER_SIZE];
    sockaddr_in clientAddr;
    int clientAddrLen = sizeof(clientAddr);

    while (true) {
    
        memset(buffer, 0, BUFFER_SIZE);

    
        int bytesReceived = recvfrom(serverSocket, buffer, BUFFER_SIZE - 1, 0,
                                      (sockaddr*)&clientAddr, &clientAddrLen);

        if (bytesReceived == SOCKET_ERROR) {
            std::cerr << "Receive error." << std::endl;
            continue;  
        }


        buffer[bytesReceived] = '\0';
        std::string message(buffer);

        std::cout << "\n[RECEIVED] " << message << std::endl;

        if (message == "SHUTDOWN") {
            std::cout << "[SERVER] Shutdown command received. Closing server." << std::endl;
            std::string response = "[SERVER] Server shutting down. Goodbye.";
            sendto(serverSocket, response.c_str(), response.length(), 0,
                   (sockaddr*)&clientAddr, clientAddrLen);
            break;
        }

        std::string response = processEvent(message);
        std::cout << "[SENDING] " << response << std::endl;

        sendto(serverSocket, response.c_str(), response.length(), 0,
               (sockaddr*)&clientAddr, clientAddrLen);
    }

    // 6
    closesocket(serverSocket);
    WSACleanup();
    std::cout << "[SERVER] Server closed." << std::endl;
    return 0;
}