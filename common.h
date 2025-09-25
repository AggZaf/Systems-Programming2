#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <cstring>
#include <time.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <dirent.h>
#include <poll.h>
#include <fcntl.h>

#define PERIOD 400
#define PERMS 0644

using namespace std;

string myperror(string msg, int exitCode);
string mytimestamp(time_t timestamp = 0);
int readAll(int, char*, size_t);
void sendStr(int fd, char* buf);
void sendStr(int fd, const char* buf);
int writeAll(int, char*, size_t);
string receiveStr(int fd);
int receiveInt(int);
void sendInt(int, int);
#endif //COMMON_H
