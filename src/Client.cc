/**
  *
  *   Client side implementation of UDP client-server model 
  *
  *   CI-0123 Proyecto integrador de redes y sistemas operativos
  *
  *
 **/

#include <stdio.h> 
#include <string.h> 
#include <sys/socket.h> 
#include <arpa/inet.h> 
#include <netinet/in.h>
#include <vector>


#include "Client.hpp"
void printVector( std::vector<std::string> piece, std::vector<std::string> amount);
void cleanHtml(std::string html);

int main(int argc, char* argv[]) {
   Client* client = new Client();
   //if we want to get all the available figures uncomment the following code
   // std::vector<std::string> figureList = client->getAll();
   std::string strFigure = client->ClientHandler();
   std::string response = client->getOneHtml(strFigure);
   //if we expect a json response instead a html we can use the following lines
   //Figure* figure = client->getOneJson(strFigure);
   //figure->print_figure()
   //delete figure;
   if (!client->isResponseInvalid(response)) {
      // <.*?>
      std::vector<std::string> pieceResponse = client->cleanHTML(response, "piece:([^<]+)"); 
      std::vector<std::string> amountResponse = client->cleanHTML(response, "amount:(\\d+)");
      printVector(pieceResponse, amountResponse);
      // cleanHtml(response);
      // std::cout << response;
   }

   // here manage html if we want and print it in a better way
   // std::cout << response << "\n" ; 
   client->close();
   return 0;
}

//Crea cliente y establece conexion
Client::Client() {
   int sockfd , n, len; 
   struct sockaddr_in other;
   memset( &other, 0, sizeof( other ) ); 
   this->client = new Socket( 's' );
   other.sin_family = AF_INET;
   other.sin_port = htons(PORT);
   other.sin_addr.s_addr = inet_addr(HOST); 
   n = client->Connect(HOST, PORT);
   if (n < 0) {
      exit(0);
   }
}

Figure* Client::getOneJson(std::string figure_str) {
   //TODO: ask kevin how should be the request to return a json
   std::string request = "GET /" + figure_str + " HTTP/1.1\r\nhost: localhost:2023\r\n\r\n";
   static char buffer[MAXLINE];
   client->Write(  request.c_str(), request.size() );
   client->Read( buffer, MAXLINE);
   buffer[MAXLINE] += '\0';
   std::string figure_buffer(buffer);
   figure_buffer = figure_buffer.substr();
   Figure* figure = new Figure(figure_buffer);
   memset(buffer, 0, sizeof(buffer));
   return figure;
}

// TODO define html representation
// return raw html, we can show it in a better way but it can give errores with external html
std::string Client::getOneHtml(std::string figure_str) {
   std::string request = "GET /" + figure_str + " HTTP/1.1\r\nhost: localhost:2023\r\n\r\n";
   static char buffer[MAXLINE];
   client->Write(  request.c_str(), request.size() );
   client->Read( buffer, MAXLINE);
   buffer[MAXLINE] += '\0';
   std::string figure_buffer(buffer);
   figure_buffer = figure_buffer.substr();
   memset(buffer, 0, sizeof(buffer));
   return figure_buffer;
}

//our intermediary needs an endpoint to use this method
std::vector<std::string> Client::getAll() {
   std::string request = "GET / HTTP/1.1\r\nhost: localhost:2023\r\n\r\n";
   static char buffer[MAXLINE];
   client->Write(request.c_str(), request.size());
   client->Read(buffer, MAXLINE);
   buffer[MAXLINE] += '\0';
   
   std::string figure_buffer(buffer);
   figure_buffer = figure_buffer.substr(73);
   std::vector<std::string> figuresList = Figure::getFiguresList(figure_buffer);
   memset(buffer, 0, sizeof(buffer));
   return figuresList;
}

std::string Client::ClientHandler() {
   std::string figure = "";
   std::cout << "Write the name of the figure\n";
   //if we want to show all the figures available display it here
   std::cin >> figure;
   return figure;
}

void Client::close() {
   this->client->Close();
}

std::vector<std::string> Client::cleanHTML(std::string htmlBuffer, std::string patternStr) {
   std::smatch match;
   std::regex pattern(patternStr); 
   std::vector<std::string> figuresList;

   while (std::regex_search(htmlBuffer, match, pattern)) { // Busque el patrón
      figuresList.push_back(match[1]); // Guarde en el vector la figura
      htmlBuffer = match.suffix(); // htmlBuffer = la parte del string que no ha sido procesada
   }

   if (figuresList.size() == 0) {
      std::cout << "Error: there are no pieces :( \n";
      exit(0);
   }
   return figuresList;
}

//this is only useful if we manage the html, we are not doing it see method getOneHtml()
void Client::printVector(std::vector<std::string> vector) {
   for (auto a : vector) {
      std::cout << a << std::endl;
   }
}

bool Client::isResponseInvalid(std::string response) {
   size_t found = response.find("error");
   if (found != std::string::npos) {
        return true; // Return true if "error" is present
    } else {
        return false; // Return false if "error" is not found
    }
}

void printVector( std::vector<std::string> piece, std::vector<std::string> amount) {
   size_t smallerSize = std::min(piece.size(), amount.size());
   for (size_t i = 0; i < smallerSize; ++i) {
        // Print elements at index i of both vectors
        if (i < piece.size()) {
            std::cout << piece[i] << ":  ";
        }
        if (i < amount.size()) {
            std::cout << amount[i];
        }
        std::cout << std::endl;
    }
}

void cleanHtml(std::string html) {
    bool withinTag = false;
    std::string outputString;

    for (char c : html) {
        if (c == '<') {
            withinTag = true;
            continue;
        } else if (c == '>') {
            withinTag = false;
            continue;
        }

        if (!withinTag && c != ' ' && c != '\n') {
            outputString += c;
        }
    }

    std::cout << "Modified string: " << outputString << std::endl;

}