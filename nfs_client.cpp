#include <iostream>
#include <fcntl.h>
#include <fstream>
#include <sys/wait.h>
#include "common.h"
#include "Sockets.h"

using namespace std;

size_t bufferSize = 4096;
size_t chankSize = 4096;
using namespace std;

long findFileSize(string filename) {
    struct stat statSource;
    stat(filename.c_str(), &statSource);
    return statSource.st_size;
}

void handler(int sig) {
    waitpid(-1, 0, WNOHANG);
}

int main(int argc, char** argv) {
    if (argc != 3)
    {
        cerr << "Usage: " << argv[0] << " -p <port_number>" << endl;
        return 1;
    }
    if (strcmp(argv[1], "-p") != 0) {
        cerr << "Wrong input.\nUsage: " << argv[0] << " -p <port_number>" << endl;
        return 1;
    }

    signal(SIGCHLD, handler);
    Server server(atoi(argv[2]));
    bool running = true;

    while (running) {
        const int fd = server.acceptConnection();
        int pid;
        if (pid = fork() == 0) {
            char buf[5], tmp;
            for (int i = 0; i < 4; i++)
                read(fd, buf + i, 1);
            buf[4] = '\0';
            read(fd, &tmp, 1);
            string input = receiveStr(fd);
            string source = input;
            if (string(buf) == "LIST") {
                DIR* dp = opendir(source.c_str());
                if (dp == NULL)
                    myperror("opendir", 5);
                dirent *dir;
                input.clear();
                while (dir = readdir(dp)) {
                    if (dir->d_ino == 0)
                        continue;
                    if (string(dir->d_name) == "." || string(dir->d_name) == "..")
                        continue;
                    input += dir->d_name;
                    input += "\n";
                }
                input.append(".");
                closedir(dp);
                sendStr(fd, input.c_str());
            }
            else if (string(buf) == "PULL") {
                int sourceFd, targetFd = fd;
                string filename = input;
                if ((sourceFd = open(source.c_str(), O_RDONLY)) < 0)
                    myperror("open", 5);
                long remaining = findFileSize(source);
                for (long i = remaining; i > 0; ) {
                    if (i == remaining)
                        sendInt(fd, (int)remaining);
                    const int toRead = (remaining < chankSize) ? remaining : i;
                    char buffer[toRead];
                    readAll(sourceFd, buffer, toRead);
                    sendInt(targetFd, toRead);
                    write(targetFd, " ", 1);
                    writeAll(targetFd, buffer, toRead);
                    i -= toRead;
                }
                close(targetFd);
                close(sourceFd);
            }
            else if (string(buf) == "PUSH") {
                char tmp;
                int chankSize, targetFd;
                string target = input;
                read(fd, &tmp, 1);
                chankSize = receiveInt(fd);
                if (chankSize == -1) {
                    string header = "PUSH " + target + " ";
                    if ((targetFd = creat(target.c_str(), PERMS)) < 0)
                        myperror("open", 5);
                    for (int received = 0; ; received+=chankSize) {
                        string firstPart = receiveStr(fd);
                        if (firstPart != header) {
                            cout << "Expected: " << header << ", Received: " << firstPart << endl;
                            break;
                        }
                        chankSize = receiveInt(fd);
                        if (chankSize == 0) {
                            close(targetFd);
                            cout << "Received file " << target << " with size: " << received << endl;
                            break;
                        }
                        read(fd, &tmp, 1);
                        char buf[chankSize];
                        readAll(fd, buf, chankSize);
                        write(targetFd, buf, chankSize);
                    }
                }
            }
            close(fd);
        }
        else
            close(fd);
    }
    return 0;
}