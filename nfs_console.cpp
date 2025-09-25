#include <iostream>
#include <fcntl.h>
#include <fstream>
#include "common.h"
#include "Sockets.h"

size_t bufferSize = 4096;
using namespace std;

void printCommandToLog(ofstream& out, string cmd) {
    out << mytimestamp() << " Command " << cmd << endl;
}

int main(int argc, char** argv)
{
    if (argc != 7)
    {
        cerr << "Usage: " << argv[0] << " -l <console-logfile> -h <host_IP> -p <host_port>" << endl;
        return 1;
    }
    string logfile, hostIP, port;
    for (int i = 1; i < 7; i+=2) {
        if (i == 0)
            continue;
        if (!strcmp(argv[i], "-l")) {
            logfile = argv[i+1];
        }
        else if (!strcmp(argv[i], "-h")) {
            hostIP = argv[i+1];
        }
        else if (!strcmp(argv[i], "-p")) {
            port = argv[i+1];
        }
        else {
            cerr << "Wrong input.\nUsage: " << argv[0] << " -l <console-logfile> -h <host_IP> -p <host_port>" << endl;
            return 1;
        }
    }

    //open logfile
    ofstream clog(logfile);
    if (!clog.is_open()) {
        cerr << "Error opening config file " << logfile << endl;
        return 2;
    }

    Client client(hostIP, stoi(port));
    int fdIn = client.getFd();
    int fdOut = client.getFd();
    bool running = true;

    while(running) {
        cout << "> "; fflush(stdout);
        string line;
        getline(cin, line);
        if (line.empty())
          continue;
        if (line == "shutdown") {
            printCommandToLog(clog, line);
            sendStr(fdOut, line.c_str());
            line = receiveStr(fdIn);
            clog << line << endl;
            cout << line << endl;
            line = receiveStr(fdIn);
            clog << line << endl;
            cout << line << endl;
            line = receiveStr(fdIn);
            clog << line << endl;
            cout << line << endl;
            line = receiveStr(fdIn);
            clog << line << endl;
            cout << line << endl;
            running = false;
        }
        else if (line.substr(0, line.find(' ')) == "add")
        {
            printCommandToLog(clog, line);
            sendStr(fdOut, line.c_str());
            while (true) {
                string response = receiveStr(fdIn);
                if (response.length() > 0) {
                    cout << response;
                    cout << endl;
                    clog << line << endl;
                }
                else
                    break;
            }
        }
        else if (line.substr(0, line.find(' ')) == "cancel")
        {
            sendStr(fdOut, line.c_str());
            printCommandToLog(clog, line);
            string response = receiveStr(fdIn);
            cout << response << endl;
            clog << line << endl;
        }
        else
        {
            cout << "Wrong input." << endl;
        }
    }

    //close socket
    client.closeFd();

    //close logfile
    clog.close();

    return 0;
}
