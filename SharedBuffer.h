#ifndef SHAREDBUFFER_H
#define SHAREDBUFFER_H

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <queue>

struct BufferItem {
    string filename, dirS, dirT, hostS, hostT;
    int portS, portT;
    bool exit() { return filename == "..."; }
    string printSource() const {
        string format = dirS + "/";
        format += filename + "@";
        format += hostS + ":" + to_string(portS);
        return "/" + format;
    }
    string printTarget() const {
        string format = dirT + "/";
        format += filename + "@";
        format += hostT + ":" + to_string(portT);
        return "/" + format;
    }
    void parseInput(string source, string target) {
        //sample: /path@host:port

        char tmpS[source.length() + 1];
        strcpy(tmpS, source.c_str());
        const char* token = strtok(tmpS, "@:");
        dirS = token;
        token = strtok(NULL, "@:");
        hostS = token;
        token = strtok(NULL, "@:");
        portS = stoi(token);
        dirS = dirS.substr(1, dirS.length());

        char tmpT[target.length() + 1];
        strcpy(tmpT, target.c_str());
        token = strtok(tmpT, "@:");
        dirT = token;
        token = strtok(NULL, "@:");
        hostT = token;
        token = strtok(NULL, "@:");
        portT = stoi(token);
        dirT = dirT.substr(1, dirT.length());
    }
};

pthread_mutex_t mtx;
pthread_cond_t cond_nonfull;
pthread_cond_t cond_nonempty;

struct Buffer
{
    BufferItem *buffer;
    int size;
    int start;
    int end;
    int count;
    Buffer(int s) {
        this->size = s;
        this->start = 0;
        this->end = -1;
        this->count = 0;
        buffer = new BufferItem[this->size];
    }
    ~Buffer() {
        delete[] buffer;
    }
    bool exists(string filename, string dirS, string hostS, int portS) const {
        pthread_mutex_lock(&mtx);
        int found = 0;
        for (int i = 0, j = start; i < count; i++, j = (j + 1) % size) {
            if (buffer[j].filename == filename)
                if (buffer[j].dirS == dirS)
                    if (buffer[j].hostS == hostS)
                        if (buffer[j].portS == portS) {
                            found = 1;
                            break;
                        }
        }
        pthread_mutex_unlock(&mtx);
        return found != 0;
    }
    bool cancel(string dirS) {
        pthread_mutex_lock(&mtx);
        queue<BufferItem> copyBuf;
        int found = 0;
        for (int i = 0, j = start; i < count; i++, j = (j + 1) % size) {
            if (buffer[j].dirS != dirS)
                copyBuf.push(buffer[j]);
            else
                found++;
        }
        this->start = 0;
        this->end = -1;
        this->count = 0;
        while (!copyBuf.empty()) {
            const BufferItem item = copyBuf.front();
            this->end = (this->end + 1) % size;
            this->buffer[this->end] = item;
            ++this->count;
            copyBuf.pop();
        }
        pthread_mutex_unlock(&mtx);
        if (found)
            pthread_cond_broadcast(&cond_nonfull);
        return found != 0;
    }
};

void place(Buffer* bf, BufferItem data)
{
    pthread_mutex_lock(&mtx);
    while (bf->count == bf->size)
    {
        fprintf(stdout, " >> Found Buffer Full\n");
        pthread_cond_wait(&cond_nonfull, &mtx);
    }
    bf->end = (bf->end + 1) % bf->size;
    bf->buffer [bf->end] = data;
    ++bf->count;
    pthread_mutex_unlock(&mtx);
    pthread_cond_signal(&cond_nonempty);
}

BufferItem obtain(Buffer* bf)
{
    BufferItem data;
    pthread_mutex_lock (&mtx);
    while (bf->count == 0)
    {
        fprintf (stdout, " >> Found Buffer Empty\n");
        pthread_cond_wait (&cond_nonempty, &mtx);
    }
    data = bf->buffer[bf->start];
    bf->start = (bf->start + 1);
    bf->start %= bf->size;
    --bf->count;
    pthread_mutex_unlock(&mtx);
    pthread_cond_signal(&cond_nonfull);
    return data;
}

#endif //SHAREDBUFFER_H
