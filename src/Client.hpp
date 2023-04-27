#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <string>
#include "Socket.h"
#include <iostream>
#include <regex>
#include <string>
#include "figure_manager/figure.hpp"

#define MAXLINE 4048 

#define PORT    8086
#define HOST    "127.0.0.1" //10.1.104.187

class Client {
    public: 
        Client();
        std::vector<std::string> getAll();
        Figure* getOneJson(std::string figure);
        std::string getOneHtml(std::string figure);
        std::vector<std::string> cleanHTML(std::string htmlBuffer, std::string patternStr);
        void close();
        std::string ClientHandler();
        void printVector(std::vector<std::string> vector);
        bool isResponseInvalid(std::string response);
    protected:
        static char buffer[MAXLINE];
        Socket * client;
};

#endif
