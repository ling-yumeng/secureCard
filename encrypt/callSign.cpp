#include "data.h"
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
namespace encrypt {
    data callSign(const data& d)
    {
        int stdin_pipe[2];
        int stdout_pipe[2];
        pipe(stdin_pipe);
        pipe(stdout_pipe);
        pid_t pid = fork();
        if(pid == 0) {
            dup2(stdin_pipe[0], STDIN_FILENO);
            dup2(stdout_pipe[1], STDOUT_FILENO);
            close(stdin_pipe[1]);
            close(stdout_pipe[0]);
            execlp("encrypt", "encrypt", "sign", NULL);
            _exit(1);
        }
        else {
            close(stdin_pipe[0]);
            close(stdout_pipe[1]);
            int dInL = d.getLength();
            write(stdin_pipe[1], (char*)&dInL, sizeof(int));
            write(stdin_pipe[1], (char*)d.getData(), dInL*sizeof(unsigned char));
            close(stdin_pipe[1]);
            int dOutL;
            char* pDOutL = (char*)&dOutL;
            while (true) {
                size_t sizeNeeded = ((char*)&dOutL)+sizeof(int) - pDOutL;
                ssize_t n = read(stdout_pipe[0], pDOutL, sizeNeeded);
                if(n == 0) {
                    break;
                }
                else if(n < sizeNeeded) {
                    pDOutL += n;
                }
                else {
                    break;
                }
            }
            auto dOutBuf = new unsigned char[dOutL];
            char* pDOutBuf = (char*)dOutBuf;
            while (true) {
                size_t sizeNeeded = ((char*)dOutBuf)+dOutL - pDOutBuf;
                ssize_t n = read(stdout_pipe[0], pDOutBuf, sizeNeeded);
                if(n == 0) {
                    break;
                }
                else if(n < sizeNeeded) {
                    pDOutBuf += n;
                }
                else {
                    break;
                }
            }
            data dOut(dOutL, dOutBuf);
            delete[] dOutBuf;
            close(stdout_pipe[0]);
            waitpid(pid, NULL, 0);
            return dOut;
        }
    }
}