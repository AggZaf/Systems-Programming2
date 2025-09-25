#include <iostream>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <pthread.h>
#include "common.h"
#include "Sockets.h"
#include "SharedBuffer.h"

using namespace std;

size_t bufferSize = 4096;
int workerLimit = 5;
int fdOut;
ofstream mlog;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

Buffer* sharedBuffer;
void *worker(void* arg);
pthread_t *tids = NULL;
pthread_t *createThreads();
void terminateThreads();

string add(string source, string target) {
    string result;
    BufferItem bi;
    bi.parseInput(source, target);
    if (sharedBuffer->exists(bi.filename, bi.dirS, bi.hostS, bi.portS)) {
        result = mytimestamp();
        result += " Already in queue: " + source;
    }
    else {
        Client client(bi.hostS, bi.portS);
        int fd = client.getFd();
        write(fd, "LIST ", 5);
        sendStr(fd, bi.dirS.c_str());
        string file;
        string files = receiveStr(fd);
        client.closeFd();
        files.pop_back();
        if (files.length() > 0) {
            istringstream iss(files);
            char delimiter = '\n';
            while (getline(iss, file, delimiter)) {
                bi.filename = file;
                string result;
                if (sharedBuffer->exists(file, bi.dirS, bi.hostS, bi.portS)) {
                    result = mytimestamp();
                    result += " Already in queue: " + bi.printSource();
                }
                else {
                    result = mytimestamp();
                    result += " Added file: " + bi.printSource() + " -> " + bi.printTarget();
                    place(sharedBuffer, bi);
                }
                cout << result << endl;
                mlog << result << endl;
                sendStr(fdOut, result.c_str());
            }
        }
        sendStr(fdOut, string("").c_str());
    }
    return result;
}

string cancel(string source) {
    string result;
    if (!sharedBuffer->cancel(source)) {
        result = mytimestamp();
        result += " Directory not synchronized: " + source;
    }
    else {
        result = mytimestamp();
        result += " Synchronization stopped for: " + source;
    }
    return result;
}

void shutdown() {
    string result;
    result = mytimestamp();
    result += " Shutting down manager...";
    cout << result << endl;
    mlog << result << endl;
    sendStr(fdOut, result.c_str());
    result = mytimestamp();
    result += " Waiting for all active workers to finish.";
    cout << result << endl;
    mlog << result << endl;
    sendStr(fdOut, result.c_str());

    terminateThreads();

    result = mytimestamp();
    result += " Processing remaining queued tasks.";
    mlog << result << endl;
    cout << result << endl;
    sendStr(fdOut, result.c_str());

    result = mytimestamp();
    result += " Manager shutdown complete.";
    cout << result << endl;
    mlog << result << endl;
    sendStr(fdOut, result.c_str());
}

void readConfig(string filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Error opening config file " << filename << endl;
        exit(1);
    }
    while (!in.eof()) {
        string line;
        getline(in, line);
        if (line.empty())
            continue;
        string source = line.substr(0, line.find(' '));
        string target = line.substr(line.find(' ') + 1);
        BufferItem bi;
        bi.parseInput(source, target);
        Client client(bi.hostS, bi.portS);
        int fd = client.getFd();
        write(fd, "LIST ", 5);
        sendStr(fd, bi.dirS.c_str());
        string file;
        string files = receiveStr(fd);
        client.closeFd();
        files.pop_back();
        if (files.length() == 0)
            continue;
        istringstream iss(files);
        char delimiter = '\n';
        while (getline(iss, file, delimiter)) {
            bi.filename = file;
            string result;
            if (sharedBuffer->exists(file, bi.dirS, bi.hostS, bi.portS)) {
                result = mytimestamp();
                result += " Already in queue: " + bi.printSource();
            }
            else {
                result = mytimestamp();
                result += " Added file: " + bi.printSource() + " -> " + bi.printTarget();
                place(sharedBuffer, bi);
            }
            cout << result << endl;
            mlog << result << endl;
        }
    }
    in.close();
}

int main(int argc, char** argv) {
    int port;
    if (argc != 11) {
        cerr << "Usage: " << argv[0] << " -l <manager_logfile> -c <config_file> -n <worker_limit> -p <port_number> -b <buffer_size>" << endl;
        return 1;
    }
    int bufSize;
    string configFile;
    for (int i = 1; i < 11; i+=2) {
        if (i == 0)
            continue;
        if (!strcmp(argv[i], "-l")) {
            mlog.open(argv[i+1]);
            if (!mlog.is_open()) {
                cerr << "Error opening config file " << argv[i+1] << endl;
                return 2;
            }
        }
        else if (!strcmp(argv[i], "-c")) {
            configFile = argv[i+1];
        }
        else if (!strcmp(argv[i], "-b")) {
            bufSize = atoi(argv[i+1]);
        }
        else if (!strcmp(argv[i], "-n")) {
            workerLimit = atoi(argv[i+1]);
        }
        else if (!strcmp(argv[i], "-p")) {
            port = atoi(argv[i+1]);
        }
        else {
            cerr << "Wrong input.\nUsage: " << argv[0] << " -l <manager_logfile> -c <config_file> "
                                                          "-n <worker_limit> -p <port_number> -b <buffer_size>" << endl;
            return 1;
        }
    }

    sharedBuffer = new Buffer(bufSize);
    tids = createThreads();  //Create worker threads
    readConfig(configFile);

    bool running = true;
    Server server(port);
    while (running) {
        int fd = server.acceptConnection();
        while (running) {
            string msg = receiveStr(fd);
            if (msg == "shutdown") {
                running = false;
                fdOut = fd;
                shutdown();
            }
            else {
                string oper, argument1, argument2;
                istringstream iss1(msg), iss2(msg), iss3(msg);
                iss1 >> oper;
                iss2 >> argument1; iss2 >> argument1;
                iss3 >> argument2; iss3 >> argument2; iss3 >> argument2;
                //add or cancel
                if (oper == "add") {
                    fdOut = fd;
                    add(argument1, argument2);
                }
                else if (oper == "cancel") {
                    sendStr(fd, cancel(argument2).c_str());
                }
            }
        }
        close(fd);
    }

    mlog.close();
    delete sharedBuffer;
    return 0;
}

void *worker(void* arg) {
    while (true) {
        BufferItem bi = obtain(sharedBuffer);
        if (bi.exit())
            break;
        cout << "Thread obtained: " << bi.filename << endl;
        Client pull(bi.hostS, bi.portS), push(bi.hostT, bi.portT);
        write(pull.getFd(), "PULL ", 5);
        string fullSource = bi.dirS + "/" + bi.filename;
        string fullTarget = bi.dirT + "/" + bi.filename;
        sendStr(pull.getFd(), fullSource.c_str());
        int fileSize = receiveInt(pull.getFd());

        write(push.getFd(), "PUSH ", 5);
        sendStr(push.getFd(), fullTarget.c_str());
        write(push.getFd(), " ", 1);
        sendInt(push.getFd(), -1);

        int chunkSize, sendBytes = 0;
        char tmp;
        while (sendBytes < fileSize) {
            chunkSize = receiveInt(pull.getFd());
            char buffer[chunkSize];
            read(pull.getFd(), &tmp, 1);
            readAll(pull.getFd(), buffer, chunkSize);

            sendStr(push.getFd(), string(string("PUSH ") + fullTarget + " ").c_str());
            sendInt(push.getFd(), chunkSize);
            write(push.getFd(), " ", 1);
            writeAll(push.getFd(), buffer, chunkSize);

            sendBytes += chunkSize;
        }
        sendStr(push.getFd(), string(string("PUSH ") + fullTarget + " ").c_str());
        chunkSize = 0;
        sendInt(push.getFd(), chunkSize);

        pull.closeFd();
        push.closeFd();

        //Write to logfile
        string mode = "PULL", details = to_string(sendBytes) + " bytes pulled", status = "SUCCESS";
        pthread_mutex_lock(&mutex);
        string result = mytimestamp() + " [" + bi.printSource() + "] [" + bi.printTarget() + "] [" + to_string(pthread_self()) + "] [" +
        mode + "] [" + status + "] [" + details + "]";
        mlog << result << endl;
        cout << result << endl;
        pthread_mutex_unlock(&mutex);

        mode = "PUSH";
        details = to_string(sendBytes) + " bytes pushed";
        pthread_mutex_lock(&mutex);
        result = mytimestamp() + " [" + bi.printSource() + "] [" + bi.printTarget() + "] [" + to_string(pthread_self()) + "] [" +
        mode + "] [" + status + "] [" + details + "]";
        mlog << result << endl;
        cout << result << endl;
        pthread_mutex_unlock(&mutex);
    }
    cout << "Thread will exit" << endl;
    pthread_exit(NULL);
}

pthread_t* createThreads() {
    tids = new pthread_t[workerLimit];
    if (tids == NULL)
        myperror("new", 1);
    for (int i = 0; i < workerLimit; i++) {
        pthread_create(&tids[i], NULL, worker, NULL);
    }
    return tids;
}

void terminateThreads() {
    BufferItem bi;
    bi.filename = "...";
    for (int i = 0; i < workerLimit; ++i)
        place(sharedBuffer, bi);

    for (int i = 0; i < workerLimit; ++i)
        pthread_join(tids[i], 0);

    pthread_mutex_destroy(&mutex);
    delete[] tids;
}