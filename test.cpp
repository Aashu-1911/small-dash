#include<iostream>
#include<unistd.h>
#include<cstring>
#include<sys/types.h>
#include<sys/wait.h>
#include<cstdlib>

using namespace std;

int main(){
    pipe pipe1[2];
    pipe pipe2[2];

    char message[200];
    char buffer[200];
    const reply[] = "Message received successfully";
    pid_t pid;

    if(pipe(pipe1) == -1){
        perror("Pipe 1 creation failed");
        exit(1);
    }
    if(pipe(pipe2) == -1){
        perror("Pipe 2 creation failed");
        exit(1);
    }

    pid = fork();

    if(pid < 0){
        perror("Fork failed");
        exit(1);
    }
    if(pid == 0){
        close(pipe1[1]);
        close(pipe2[0]);

        cout<<"Child process started\n";
        cout<<"Enter child pid: "<<getpid()<<"\n";

        ssize_t n = read(pipe1[0], buffer, sizeof(buffer)-1);
        if(n <= 0){
            perror("Child creation failed");
            exit(1);
        }
        buffer[n] = '\0';
        cout<<"Child received: "<<buffer<<"\n";
        write(pipe2[1], reply, strlen(reply)+1);
        cout<<"Child sent message to Parent\n";
        close(pipe1[0]);
        close(pipe2[1]);
        cout<<"Child process terminated\n";
        exit(0);
    }
    else{
        close(pipe1[0]);
        close(pipe2[1]);
        cout<<"\nParent Process Started\n";
        cout<<"Parent PID : "<<getpid()<<"\n";
        cout<<"Child PID : "<<pid<<"\n";

        cout<<"\nEnter a message for child: ";
        cin.getline(message, sizeof(message));

        write(pipe1[1], message, strlen(message)+1);
        cout<<"\nParent message sent successfully\n";

        ssize_t n = read(pipe2[0], buffer, sizeof(buffer)-1);
        if(n<=0){
            perror("Parent read failed");
            exit(1);
        }
        buffer[n] = '\0';
        cout<<"Parent Received : "<<buffer<<"\n";
        close(pipe1[1]);
        close(pipe2[0]);

        wait(NULL);
        cout<<"\nChild process completed successfully\n";
        cout<<"\nParent process terminated\n";
    }
}