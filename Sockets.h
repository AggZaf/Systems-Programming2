#ifndef SOCKETS_H_
#define SOCKETS_H_

#include <cstdio>
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <sys/types.h> /* sockets */
#include <sys/socket.h> /* sockets */
#include <netinet/in.h> /* internet sockets */
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "common.h"

using namespace std;

class Server
{
	sockaddr_in myaddr;
	int lsock;
public:
	Server(const int port, const int queueSize = 10)
	{
		if ((lsock = socket (AF_INET, SOCK_STREAM, 0)) == -1)
			myperror("socket", 2);
		myaddr.sin_family = AF_INET;
		myaddr.sin_port = htons (port); /* port to listen */
		myaddr.sin_addr.s_addr = htonl (INADDR_ANY) ;
		if (bind (lsock, (struct sockaddr*) &myaddr, sizeof (myaddr)) < 0) /* bind address to socket */
			myperror("bind", 2);
		if (listen (lsock, queueSize) != 0) /* listen for connections */
			myperror("listen", 2);
	}
	int acceptConnection() const {
		sockaddr_in client_addr;
		int fd;
		if ((fd = accept (lsock, NULL, NULL)) == -1)
			myperror("accept", 2);
		return fd;
	}
};

class Client {
	string hostname;
	int port, sock;
	hostent *hp ; /* to resolve server ip */
	sockaddr_in servadd ; /* The address of server */
public:
	Client(string hostname, const int port) {
		this->hostname = hostname;
		this->port = port;

		/* Create socket */
		if ((sock = socket (AF_INET, SOCK_STREAM, 0) ) == -1)
			myperror("socket", 2);

		/* lookup server ’s address and connect there */
		if ((hp = gethostbyname (hostname.c_str())) == NULL) {
			herror ("gethostbyname");
			myperror("gethostbyname", 2);
		}

		memcpy(&servadd.sin_addr, hp->h_addr, hp->h_length);
		servadd.sin_family = AF_INET; /* set socket type */
		servadd.sin_port = htons(this->port); /* set port number */
		if (connect (sock, (sockaddr*)&servadd, sizeof (servadd)) != 0)
			myperror("connect", 2);
	}
	int getFd() const { return sock; }
	void closeFd() { close(sock); }
};

#endif /* SOCKETS_H_ */
