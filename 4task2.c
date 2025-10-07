#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int main() {
    int fd = open("result_file", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    dup2(fd, 1); // 1 = STDOUT_FILENO
    close(fd);
    
    int newpid = fork();
    
    if (newpid == 0) {
        // Дочерний процесс
        char *args[] = {"./child_process", NULL};
        execvp(args[0], args);
        perror("execvp child_process failed");
        return 1;
    } else if (newpid > 0) {
        // Родительский процесс - ждем завершения дочернег
        char *args[] = {"./parent_process", NULL};
        execvp(args[0], args);
        perror("execvp parent_process failed");
        return 1;
    } else {
        perror("fork");
        return 1;
    }
}
