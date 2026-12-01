#include <iostream>
#include <unistd.h>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstdlib>
using namespace std;

int main()
{
    int pipe1[2];  // Parent to Child
    int pipe2[2];  // Child to Parent

    pid_t pid;

    char message[100];
    char buffer[100];
    const char reply[] = "Message received successfully!";

    // Creating first pipe
    if (pipe(pipe1) == -1)
    {
        perror("Pipe 1 creation failed");
        exit(1);
    }

    // Creating second pipe
    if (pipe(pipe2) == -1)
    {
        perror("Pipe 2 creation failed");
        exit(1);
    }

    // Creating child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }

    // CHILD PROCESS
    if (pid == 0)
    {
        // Close unused pipe ends
        close(pipe1[1]);
        close(pipe2[0]);

        cout << "\nChild Process Started" << endl;
        cout << "Child PID: " << getpid() << endl;

        // Read message from parent
        ssize_t n = read(pipe1[0], buffer, sizeof(buffer) - 1);

        if (n <= 0)
        {
            perror("Child read failed");
            exit(1);
        }

        buffer[n] = '\0';

        cout << "Child received: " << buffer << endl;

        // Send reply to parent
        write(pipe2[1], reply, strlen(reply) + 1);

        cout << "Child sent reply to parent." << endl;

        // Close pipe ends
        close(pipe1[0]);
        close(pipe2[1]);

        cout << "Child Process Terminated." << endl;

        exit(0);
    }

    // PARENT PROCESS
    else
    {
        // Close unused pipe ends
        close(pipe1[0]);
        close(pipe2[1]);

        cout << "\nParent Process Started" << endl;
        cout << "Parent PID: " << getpid() << endl;
        cout << "Child PID: " << pid << endl;

        // Take input from user
        cout << "\nEnter a message for child: ";
        cin.getline(message, sizeof(message));

        // Send message to child
        write(pipe1[1], message, strlen(message) + 1);

        cout << "\nParent sent message to child." << endl;

        // Read reply from child
        ssize_t n = read(pipe2[0], buffer, sizeof(buffer) - 1);

        if (n <= 0)
        {
            perror("Parent read failed");
            exit(1);
        }

        buffer[n] = '\0';

        cout << "Parent received: " << buffer << endl;

        // Close remaining pipe ends
        close(pipe1[1]);
        close(pipe2[0]);

        // Wait for child termination
        wait(NULL);

        cout << "\nChild process completed successfully." << endl;
        cout << "Parent Process Terminated." << endl;
    }

    return 0;
}
