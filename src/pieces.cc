/**
  *
  *   Client side implementation of UDP client-server model 
  *
  *   CI-0123 Proyecto integrador de redes y sistemas operativos
  *
 **/

#include <stdlib.h>
#include <sys/types.h>
#include <string.h>	// memset
#include <unistd.h>
#include <stdio.h> 
#include <string.h> 
#include <sys/socket.h> 
#include <arpa/inet.h> 
#include <netinet/in.h>
#include <regex>
#include <iostream>
#include <sys/syscall.h>
#include <csignal>

#include "figure_manager/figure.hpp"
#include "VSocket.h"
#include "Socket.h"

#define PORT         2027
#define MAXLINE      4048 

char* read_json_file(std::string& file_name);
bool isJson(char* request);
bool correctRequest(char * request);
void signalHandler(int signal);

int main() {
   std::signal(SIGINT, signalHandler);
   std::signal(SIGTERM, signalHandler);
   VSocket *listening, *attending, *shouting;
   int childpid;
   char buffer[ MAXLINE ];
   char *direction = (char *) "0dog/127.0.0.1";
   struct sockaddr_in other;

   shouting = new Socket( 'd' );

   memset( &other, 0, sizeof( other ) ); 
   
   other.sin_family = AF_INET; 
   other.sin_port = htons(PORT); 
   other.sin_addr.s_addr = INADDR_ANY; 

   shouting->sendTo( (void *) direction, strlen( direction ), (void *) & other ); 
   printf("Piece server: Status -> Up. Information sended\n");

   shouting->Close();

   listening = new Socket( 's' );

   listening->Bind( PORT );
   listening->Listen( 5 );

   while (true) {
      // Mantengase escuchando para futuras conexiones
      attending = listening->Accept();
      printf("Pasando solicitud a un agente\n");
      childpid = fork();
      // Si falla el fork()
      if (childpid < 0) {
         perror( "server: fork error" );
      } else if (childpid == 0) { // Si es el proceso hijo
         listening->Close();
         memset( buffer, 0, MAXLINE );
         attending->Read( buffer, MAXLINE );
         printf("Atendiendo solicitud\n");
         memset( buffer, 0, MAXLINE );
         std::string figurePosition = "figure_manager/figures/dog.json";
         char* figure = read_json_file(figurePosition);

         if (isJson(figure)) {
            // Devuelva todo el .json
            snprintf(buffer, MAXLINE, "HTTP/1.1 200 OK\r\n"
                                          "Content-Type: application/json\r\n"
                                          "Content-Length: %zu\r\n"
                                          "\r\n"
                                          "%s", strlen(figure) ,figure);

            attending->Write(buffer);
         } else {
            // Quítele todos los caracteres del .json
            std::string strFigure(figure);
            std::regex regex_chars("[,{}\\[\\]\"\\\"]");
            std::string texto_modificado = std::regex_replace(strFigure, regex_chars, "");
            // Empiece a construir la respuesta
            std::string respuesta = "HTTP/1.1 200 OK\r\n"
                                       "Content-Type: text/html\r\n"
                                       "\r\n"
                                       "<html>\n"
                                       "<body>\n";
            
            std::istringstream stream(texto_modificado);
            std::string line;
            // Ponga cada línea del .json para pasarlo a html
            while (std::getline(stream, line)) {
                respuesta = respuesta + "<h2>" + line + "</h2>\n";
            }
            respuesta += "</body>\n"
                         "</html>";
            // Si apetece hacer un debug
            // std::cout << "\n\n\n\n\n\n\n\n\n\n" << respuesta;
            snprintf(buffer, MAXLINE, respuesta.data());
            attending->Write(buffer);
         }
         
         delete figure;
         attending->Close();
         exit( 0 );
      }
   }
   
   listening->Close();
   return 0;
 
} 

char* read_json_file(std::string& file_name) {
    std::ifstream file(file_name);
    if (!file.is_open()) {
        std::cerr << "ERROR: Unable to open file: " << file_name << std::endl;
        return nullptr;
    }
    std::string json_string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();
    char* name = new char[json_string.length()+1];
    snprintf(name, json_string.length()+1, "%s", json_string.c_str());
    return name;
}

bool isJson(char* request) {
   bool correct = false;
   std::string request_str(request);
   if (request_str.substr(0, 4) == "json") {
      correct = true;
   }
   return correct;
}

void warningShutDown() {
   VSocket* shouting = new Socket( 'd' );

   struct sockaddr_in other;

   char *direction = (char *) "1dog/127.0.0.1";
   shouting = new Socket( 'd' );
   other.sin_family = AF_INET; 
   other.sin_port = htons(PORT); 
   other.sin_addr.s_addr = INADDR_ANY;

   shouting->sendTo( (void *) direction, strlen( direction ), (void *) & other );
   shouting->Close();
}

void signalHandler(int signal) { 
   std::cout << "\nServer stopped by user. " << "In thread: "<< gettid()
   << std::endl;
   // here call method to get out of routetables
   warningShutDown();
   exit(0);
}
