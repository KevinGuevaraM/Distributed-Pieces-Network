/**
 *  Establece la definición de la clase Socket para efectuar la comunicación
 *  de procesos que no comparten memoria, utilizando un esquema de memoria
 *  distribuida.  El desarrollo de esta clase se hará en varias etapas, primero
 *  los métodos necesarios para los clientes, en la otras etapas los métodos para el servidor,
 *  manejo de IP-v6, conexiones seguras y otros
 *
 *  Universidad de Costa Rica
 *  ECCI
 *  CI0123 Proyecto integrador de redes y sistemas operativos
 *  2023-ii
 *  Grupos: 2
 *
 **/

#include <cstddef>
#include <stdexcept>
#include <cstdio>
#include <cstring>			// memset

#include <sys/socket.h>
#include <arpa/inet.h>			// ntohs
#include <unistd.h>			// close
//#include <sys/types.h>
#include <arpa/inet.h>
#include <netdb.h>			// getaddrinfo, freeaddrinfo

#include "VSocket.h"


/**
  *  Class initializer
  *     use Unix socket system call
  *
  *  @param     char t: socket type to define
  *     's' for stream
  *     'd' for datagram
  *  @param     bool ipv6: if we need a IPv6 socket
  *
 **/
void VSocket::InitVSocket( char t, bool IPv6 ){
   if (t == 's') {
      this->port = SOCK_STREAM;
   } else if (t == 'd') {
      this->port = SOCK_DGRAM;
   }
  
   if (IPv6) {
      this->idSocket = socket(AF_INET6, this->port, 0);
      this->family = AF_INET6;
   } else {
      this->idSocket = socket(AF_INET, this->port, 0);
      this->family = AF_INET;
   }

  this->IPv6 = IPv6;

}


/**
  *  Class initializer
  *     use Unix socket system call
  *
  *  @param     int id: descriptor for an already opened socket (accept)
  *
 **/
void VSocket::InitVSocket( int id ){

   this->idSocket = id;

}


/**
  * Class destructor
  *
 **/
VSocket::~VSocket() {

   this->Close();

}


/**
  * Close method
  *    use Unix close system call (once opened a socket is managed like a file in Unix)
  *
 **/
void VSocket::Close(){
   int st;
   st = close(this->idSocket);
   if ( -1 == st ) {
      perror("Error");
   }
}


/**
  * DoConnect method
  *   use "connect" Unix system call
  *
  * @param      char * host: host address in dot notation, example "10.1.104.187"
  * @param      int port: process address, example 80
  *
 **/
int VSocket::DoConnect( const char * hostip, int port ) {
   int st;
   struct sockaddr_in addr;
   addr.sin_family = this->family;
   // addr.sin_addr.s_addr = INADDR_ANY;
   inet_pton(this->family, hostip, &(addr.sin_addr));
   addr.sin_port = htons(port);
   st = connect(this->idSocket, (struct sockaddr *)&addr, sizeof(addr));
   if (st < 0) {
      perror("DoConnect()" );
   } else {
      printf("Connection created\n");
   }

   return st;
}


/**
  * DoConnect method
  *   use "connect" Unix system call
  *
  * @param      char * host: host address in dns notation, example "os.ecci.ucr.ac.cr"
  * @param      char * service: process address, example "http"
  *
 **/
int VSocket::DoConnect( const char *host, const char *service ) {
   int st;

   if ( 0 == st ) {
   } else {
      throw std::runtime_error( gai_strerror( st ) );
   }

   return st;

}


/**
  * Listen method
  *
  * @param      int queue: max pending connections to enqueue (server mode)
  *
  *  This method define how many elements can wait in queue
  *
 **/
int VSocket::Listen( int queue ) {
   int st = -1;
   st = listen(this->idSocket, queue);
   if ( -1 == st ) {
      throw std::runtime_error( "VSocket::Listen( int )" );
   }

   return st;

}

/**
  * Bind method
  *    use "bind" Unix system call (man 3 bind) (server mode)
  *
  * @param      int port: bind a unamed socket to a port defined in sockaddr structure
  *
  *  Links the calling process to a service at port
  *
 **/
int VSocket::Bind( int port ) {
   int st = -1;
   struct sockaddr_in host4;
   memset( (char *) &host4, 0, sizeof( host4 ) );
   host4.sin_family = AF_INET;
   host4.sin_addr.s_addr = htonl ( INADDR_ANY );   
   host4.sin_port = htons(port);
   memset(host4.sin_zero, '\0', sizeof (host4.sin_zero));
   
   st = bind(this->idSocket, (sockaddr*) &host4, sizeof(host4));
   if (st == -1) {
      throw( std::runtime_error( "VSocket::<Bind>, bind" ));
   }
   return st;

}


/**
  * DoAccept method
  *    use "accept" Unix system call (man 3 accept) (server mode)
  *
  *  @returns   a new class instance
  *
  *  Waits for a new connection to service (TCP mode: stream)
  *
 **/
int VSocket::DoAccept(){
   int st = -1;
   struct sockaddr addr;
   memset( (char *) &addr, 0, sizeof( addr ) );
   socklen_t size = sizeof(addr);
   st = accept(this->idSocket, &addr, &size);
   if ( -1 == st ) {
      throw std::runtime_error( "VSocket::DoAccept()" );
   }

   return st;
}


/**
  * Shutdown method
  *    use "shutdown" Unix system call (man 3 shutdown)
  *
  *  @param	int mode define how to cease socket operation
  *
  *  Partial close the connection (TCP mode)
  *
 **/
int VSocket::Shutdown( int mode ) {
   int st = -1;

   if ( -1 == st ) {
      throw std::runtime_error( "VSocket::Shutdown( int )" );
   }

   return st;

}


/**
  *  sendTo method
  *
  *  @param	const void * buffer: data to send
  *  @param	size_t size data size to send
  *  @param	void * addr address to send data
  *
  *  Send data to another network point (addr) without connection (Datagram)
  *
 **/
size_t VSocket::sendTo( const void * buffer, size_t size, void * addr ) {
   struct sockaddr* info = (sockaddr*) addr;
   int st = sendto(this->idSocket, buffer, size, 0, info, sizeof(*info) );
   if (st == -1) {
      throw( std::runtime_error( "VSocket::<sendTo>" ));
   }
   return st;
}


/**
  *  recvFrom method
  *
  *  @param	const void * buffer: data to send
  *  @param	size_t size data size to send
  *  @param	void * addr address to receive from data
  *
  *  @return	size_t bytes received
  *
  *  Receive data from another network point (addr) without connection (Datagram)
  *
 **/
size_t VSocket::recvFrom( void * buffer, size_t size, void * addr ) {
   struct sockaddr_in* info = (sockaddr_in*) addr;
   socklen_t a = sizeof(*info);
   int st = recvfrom(this->idSocket, buffer, size, 0, (sockaddr*) (info), &a );
   if (st == -1) {
      throw( std::runtime_error( "VSocket::<recvFrom>" ));
   }
   return st;
}

