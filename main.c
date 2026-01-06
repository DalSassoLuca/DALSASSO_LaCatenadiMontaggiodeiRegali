#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main() {
    int pipeAB[2], pipeBC[2];

    pid_t pidB = fork();

    if (pidB == 0) {

        close(pipeAB[1]);
        close(pipeBC[0]);

        int peso;
        while (read(pipeAB[0], &peso, sizeof(int)) > 0) {
            printf("Elfo B: ricevuto giocattolo da %d kg\n", peso);

            if (peso <= 15) {
                printf("Elfo B: ok (<=15), inoltro %d kg\n", peso);
                write(pipeBC[1], &peso, sizeof(int));
            } else {
                printf("Elfo B: scarto %d kg (troppo pesante)\n", peso);
            }
        }

        close(pipeAB[0]);
        close(pipeBC[1]);
        exit(0);
    }

    pid_t pidC = fork();

    if (pidC == 0) {
        close(pipeAB[0]);
        close(pipeAB[1]);
        close(pipeBC[1]);

        int peso;
        int totale = 0;
        int count = 0;

        while (read(pipeBC[0], &peso, sizeof(int)) > 0) {
            printf("Elfo C: ricevuto giocattolo da %d kg\n", peso);
            totale += peso;
            count++;
        }

        printf("Peso totale della slitta: %d kg con %d giocattoli\n", totale, count);

        close(pipeBC[0]);
        exit(0);
    }

    close(pipeAB[0]);
    close(pipeBC[0]);
    close(pipeBC[1]);


    for (int i = 1; i <= 10; i++) {
        int peso = (rand() % 20) + 1;
        printf("Elfo A: invio giocattolo da %d kg\n", peso);
        write(pipeAB[1], &peso, sizeof(int));
    }
    close(pipeAB[1]);

    wait(NULL);
    wait(NULL);

    return 0;
}