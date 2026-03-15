#include <unistd.h>
#include <sys/wait.h>
#include "data.h"
#include <string.h>
namespace encrypt {
    data callDecrypt(data d)
    {
        int stdin_pipe[2];
        int stdout_pipe[2];
        pipe(stdin_pipe);
        pipe(stdout_pipe);
        pid_t pid = fork();
        if(pid == 0)
        {
            dup2(stdin_pipe[0], STDIN_FILENO);
            dup2(stdout_pipe[1], STDOUT_FILENO);
            close(stdin_pipe[1]);
            close(stdout_pipe[0]);
            execlp("encrypt", "encrypt", "decrypt", NULL);
            _exit(1);
        }
        else
        {
            close(stdin_pipe[0]);
            close(stdout_pipe[1]);
            int dInL = d.getLength();
            write(stdin_pipe[1], (char*)&dInL, sizeof(int));
            write(stdin_pipe[1], (char*)d.getData(), dInL*sizeof(unsigned char));
            close(stdin_pipe[1]);
            char dOutLBuf[sizeof(int)];
            int dOutL;
            char* pDOutL = (char*)&dOutL;
            while(true) {
                unsigned short sizeNeeded = ((char*)&dOutL)+sizeof(int) - pDOutL;
                if(sizeNeeded == 0)
                    break;
                else {
                    ssize_t n;
                    n = read(stdout_pipe[0], dOutLBuf, sizeNeeded);
                    if(n == 0)
                        return data(0);
                    memcpy(pDOutL, dOutLBuf, n);
                    pDOutL += n;
                }
            }
            unsigned char* dOut = new unsigned char[dOutL];
            char* pDOut = (char*)dOut;
            while(true) {
                unsigned short sizeNeeded = ((char*)dOut)+dOutL - pDOut;
                if(sizeNeeded == 0)
                    break;
                else {
                    ssize_t n;
                    n = read(stdout_pipe[0], pDOut, sizeNeeded);
                    if(n==0) return data(0);
                    pDOut += n;
                }
            }
            data retv(dOutL, dOut);
            delete[] dOut;
            close(stdout_pipe[0]);
            waitpid(pid, NULL, 0);
            return retv;
        }
    }
}