/**
  *
  *   Intermediary implementation of UDP client-server model 
  *
  *   CI-0123 Proyecto integrador de redes y sistemas operativos
  *
 **/

#include <stdlib.h>
#include <sys/types.h>
#include <string.h>	// memset
#include <unistd.h>
#include <stdio.h> 
#include <sys/socket.h> 
#include <sys/wait.h> 
#include <arpa/inet.h> 
#include <netinet/in.h>
#include <regex>
#include <iostream>
#include <map>
#include <sstream>
#include <thread>
#include <csignal>

#include "VSocket.h"
#include "Socket.h"

#define ATTENDING_PORT     8086
#define ROUTING_PORT       2023
#define PIECES_PORT        2027
#define MAXLINE            4048
#define MY_IP              "127.0.0.1"
#define PORT               8080
#define HOST               "127.0.0.1" //10.1.104.187

// IP de capa 3 172.16.123.44
// IP de capa 2 172.16.123.53
struct struct_uwu {
   int action;
   char figures[1024];
   char ip[256];
};

bool correctRequest(char * request);
bool searchFor(std::string request,  std::shared_ptr<std::map<std::string, char*>> routeTable);
void signalHandler(int signal);
std::shared_ptr<std::map<std::string, char*>> asociatedServers;
std::shared_ptr<std::map<std::string, char*>> routeTable;
Socket* socketToIntermediary();

void intermediary_handler(void* request) {
   VSocket* attending = (VSocket*) request;

   struct sockaddr other;
   memset( &other, 0, sizeof( other ) );
   
   struct_uwu uwu;
   while (true) {
      attending->recvFrom( reinterpret_cast<void*>(&uwu), sizeof(struct_uwu), reinterpret_cast<void*>(&other) );

      // Separación de figuras
      std::vector<std::string> figures;
      std::string figure;
      std::istringstream si(uwu.figures);
      while (std::getline(si, figure, ',')) {
         figures.push_back(figure);
      }
      // Manejo de acciones
      switch (uwu.action) {
      case 1:
         // Insertar
         // Insertar uwu.figures
         for(std::string piece: figures) {
            // Insertar figura a la ip uwu.ip
            auto check = routeTable.get()->emplace(piece, uwu.ip);
            if (check.second) {
               std::cout << "Elemento añadido exitosamente" << std::endl;
            } else {
               std::cout << "El elemento ya existía en el mapa" << std::endl;
            }
         }
         break;
      
      case 2:
         // Update inutil=== insertar
         for(std::string piece: figures) {
            // Insertar figura a la ip uwu.ip
            auto check = routeTable.get()->emplace(piece, uwu.ip);
            if (check.second) {
               std::cout << "Elemento añadido exitosamente" << std::endl;
            } else {
               std::cout << "El elemento ya existía en el mapa" << std::endl;
            }
         }
         break;

      case 3:
         // Eliminar
         // Eliminar uwu.figures
         for (const auto& pair : *routeTable.get()) {
            if (pair.second == uwu.ip) {
               routeTable.get()->erase(pair.first);
            }
         }
         break;

      default:
         break;
      }
      
   }
      attending->Close();
}

void intermediary_thread() {
   // Haga cosas de intermediario-intermediario
   VSocket* searching = new Socket( 'd' );
   searching->Bind( ROUTING_PORT );
   std::thread worker(intermediary_handler, searching);
   worker.detach();
}

void pieces_handler(void* request) {
   VSocket* attending = (VSocket*) request;

   struct sockaddr other;
   memset( &other, 0, sizeof( other ) );
   char buffer[MAXLINE];
   while (true) {
      int size = attending->recvFrom( (void *) buffer, MAXLINE, (void *) &other );
      // Recibió una señal de servidor de piezas
      printf("Recibiendo informacion de servidor de piezas\n");
   

      std::string mssgRcvd(buffer);

      int action = -1;
      std::string piece = "";
      const char* route = (char*)"";
      action = stoi(mssgRcvd.substr(0,1));
      int pos = mssgRcvd.find("/");
      piece = mssgRcvd.substr(1,pos-1);
      route = mssgRcvd.substr(pos+1).c_str();
      if (action == 0) {
         asociatedServers.get()->emplace(piece, (char *)route);
         std::cout << "Agregué una figura" << std::endl;
      } else if (action == 1) {
         asociatedServers.get()->erase(piece);
         std::cout << "Borré una figura" << std::endl;
      }

      // Sección avisarle a los demás intermediarios
      std::stringstream keysString;
      size_t asociatedServerSize = asociatedServers.get()->size()+1;
      size_t count = 0;
      for (auto iterator = asociatedServers.get()->begin(); iterator != asociatedServers.get()->end(); ++iterator) {
         keysString << iterator->first;
         if (++count < asociatedServerSize) {
            keysString << ",";
         }
      }
      char associatedServerFigures[1024];
      keysString.str().copy(associatedServerFigures, sizeof(associatedServerFigures));
      associatedServerFigures[keysString.str().size()-1] = '\0';
      std::cout << "all associated Figures" << associatedServerFigures << std::endl;
      struct_uwu uwu;
      memset(&uwu, 0, sizeof(uwu));
      uwu.action = 1;
      strncpy(uwu.figures, associatedServerFigures, sizeof(uwu.figures));
      strncpy(uwu.ip, MY_IP, sizeof(uwu.ip));
      
      struct sockaddr_in otherIntermediary;
      otherIntermediary.sin_family = AF_INET;
      otherIntermediary.sin_port = htons(2050); //CAMBIAR, ESTO VA ROUTING_PORT
      otherIntermediary.sin_addr.s_addr = INADDR_ANY;
      attending->sendTo(reinterpret_cast<void*>(&uwu), sizeof(struct_uwu), reinterpret_cast<void*>(&otherIntermediary));
      // Fin sección avisar a los demás intermediarios
   }
      attending->Close();

}

void pieces_thread() {
   // Haga cosas de intermediario-intermediario
   VSocket* searching = new Socket( 'd' );
   searching->Bind(PIECES_PORT);
   std::thread worker(pieces_handler, searching);
   worker.detach();
   
}

void attending_handler(void* request) {
   VSocket* attending = (VSocket*) request;
   char buffer[MAXLINE];

   memset( buffer, 0, MAXLINE );
   attending->Read( buffer, MAXLINE );
   if (correctRequest(buffer)) {
      printf("Atendiendo solicitud\n");
      std::string request_str(buffer);
      // Expresión regular para conseguir nombre de la figura
      std::regex patron("GET /([^ ]+) HTTP/1.1");
      std::smatch results;
      std::regex_search(request_str, results, patron);
      // results[1] tiene el nombre de la figura
      request_str = results[1];
      if(searchFor(request_str, asociatedServers)) {
         printf("Conectando con Servidor de piezas\n");
         VSocket* aux;

         struct sockaddr_in other;
         memset( &other, 0, sizeof( other ) ); 
         aux = new Socket( 's' );
         other.sin_family = AF_INET;
         other.sin_port = htons(PIECES_PORT);
         other.sin_addr.s_addr = inet_addr("127.0.0.1"); 
         aux->Connect("127.0.0.1", PIECES_PORT);

         aux->Write(request_str.c_str());
         aux->Read(buffer, MAXLINE);
         attending->Write(buffer);
         aux->Close();

      } else if (searchFor(request_str, routeTable)) {
         // La figura está en un servidor intermediario
         std::string ip;
         if (auto router = routeTable.get()->find(request_str); router != routeTable.get()->end()) {
            ip = router->second;
            // ip.c_str();
         }
         Socket* socket = socketToIntermediary();
         std::string request = "GET /" + request_str + " HTTP/1.1\r\nhost: localhost:2023\r\n\r\n";
         static char bufferHttp[MAXLINE];
         socket->Write(  request.c_str(), request.size() );
         socket->Read( bufferHttp, MAXLINE);
         bufferHttp[MAXLINE] += '\0';
         attending->Write(bufferHttp);
         memset(bufferHttp, 0, sizeof(bufferHttp));

      } else {
         printf("Error de solicitud: Pieza\n");
         memset( buffer, 0, MAXLINE );
         attending->Write((char *)"Error 1: Pieza no almacenada\n");
      }
      
   } else {
      printf("Error de solicitud: Formato\n");
      memset( buffer, 0, MAXLINE );
      attending->Write((char *)"Error 2: Formato incorrecto\n");
   }
   attending->Close();
}


void attending_thread() {
   VSocket* listening = new Socket( 's' );
   listening->Bind( ATTENDING_PORT );
   listening->Listen( 10 );

   VSocket* attending;
   while (true) {
      attending = listening->Accept();
      printf("Pasando solicitud a un agente\n");
      std::thread worker(attending_handler, attending);
      worker.detach();
   }
}


int main() {
   std::signal(SIGINT, signalHandler);
   std::signal(SIGTERM, signalHandler);

   routeTable = std::make_shared<std::map<std::string, char*>>();
   asociatedServers = std::make_shared<std::map<std::string, char*>>();

   std::thread attendingThread(attending_thread);
   std::thread intermediaryThread(intermediary_thread);
   std::thread piecesThread(pieces_thread);
   attendingThread.join();
   intermediaryThread.join();
   piecesThread.join();
   return 0;
}

void signalHandler(int signal) {
   VSocket* routing = new Socket( 'd' );
   routing->Bind( 6666 ); //lml

   struct_uwu structUwu;
   memset(&structUwu, 0, sizeof(struct_uwu));
   structUwu.action = 3;
   char figuresData[1024] = "";
   strncpy(structUwu.figures, figuresData, sizeof(structUwu.figures));
   char ip[1024] = MY_IP;
   strncpy(structUwu.ip, MY_IP, sizeof(structUwu.ip));
   
   
   struct sockaddr_in other;
   other.sin_family = AF_INET;
   other.sin_port = htons(2050); // ROUTING_PORT, puede dar errores en la misma pc
   other.sin_addr.s_addr = INADDR_ANY;

   routing->sendTo(reinterpret_cast<void*>(&structUwu), 
   sizeof(struct_uwu), reinterpret_cast<void*>(&other));
   routing->Close();
   exit(0);
}

bool correctRequest(char * request) {
   bool correct = false;
   std::string request_str(request);
   if (request_str.substr(0, 3) == "GET") {
      correct = true;
   }
   return correct;
}

bool searchFor(std::string request, std::shared_ptr<std::map<std::string, char*>> routeTable) {
    bool inRouteTable = false;
    if(auto router = routeTable.get()->find(request); router != routeTable.get()->end()) {
         inRouteTable = true;
    }
    return inRouteTable;
}

std::string findValue(std::shared_ptr<std::map<std::string, char*>> map, std::string key) {
   if (auto router = map.get()->find(key); router != map.get()->end()) {
      return router->second;
   }
   
} 

Socket* socketToIntermediary() {
   Socket * client;
   int sockfd , n, len; 
   struct sockaddr_in other;
   memset( &other, 0, sizeof( other ) ); 
   client = new Socket( 's' );
   other.sin_family = AF_INET;
   other.sin_port = htons(PORT);
   other.sin_addr.s_addr = inet_addr(HOST); 
   n = client->Connect(HOST, PORT);
   if (n < 0) {
      std::cout << "ERROR: intermediary http request to other intermediary fails";
   }
   return client;
}