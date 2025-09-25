#include "common.h"

extern size_t bufferSize;

string myperror(string msg, int exitCode) {
    if (exitCode >= 0) {
        cerr << msg << ": " << strerror(errno) << endl;
        exit(exitCode);
    }
    return msg + ": " + strerror(errno);
}

string mytimestamp(time_t timestamp) {
    const int timestampLength = 20;
    char output[timestampLength];
    if (timestamp == 0)
        timestamp = time(NULL);
    tm *datetime = localtime(&timestamp);
    strftime(output, timestampLength, "%Y-%m-%d %H:%M:%S", datetime);
    string result = "["; result += output; result += "]";
    return result;
}

int writeAll(int fd, char* buf, size_t size)
{
    int sent=0, total = size;
    while(size)
    {
        const size_t actualSize = size <= bufferSize ? size : bufferSize;
        const int b = write(fd, buf+sent, actualSize);
        if (b > 0) {
            size -= b;
            sent += b;
        }
        else
            myperror("writeAll", errno);
    }
    return total;
}

void sendInt(int fd, int value)
{
    if (write(fd, &value, sizeof(int)) < 0)
        myperror("sendInt", errno);
}

int readAll(int fd, char* buf, size_t size)
{
    int received=0, total = size;
    while(size)
    {
        const size_t actualSize = size <= bufferSize ? size : bufferSize;
        const int b = read(fd, buf+received, actualSize);
        if (b > 0) {
            size -= b;
            received += b;
        }
        else
            myperror("readAll", errno);
    }
    return total;
}

int receiveInt(int fd)
{
    int value = 0;
    if (read(fd, &value, sizeof(int)) < 0)
        myperror("receiveInt", errno);
    return value;
}

void sendStr(int fd, const char* buf)
{
    char* t = (char*)buf;
    sendStr(fd, t);
}

void sendStr(int fd, char* buf)
{
    int msgLen = strlen(buf);
    msgLen++;
    sendInt(fd, msgLen);
    writeAll(fd, buf, msgLen);
}


string receiveStr(int fd)
{
    int msgLen = receiveInt(fd);
    char msg[msgLen];
    readAll(fd, msg, msgLen);
    return string(msg);
}
