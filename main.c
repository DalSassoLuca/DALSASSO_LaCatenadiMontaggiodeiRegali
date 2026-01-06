#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

typedef struct { int id, peso; } Giocattolo;

#define N 10
#define MAXP 20
#define LIM 15

void elfoA(int w) {
    srand(time(NULL) ^ getpid());
    for (int i = 1; i <= N; i++) {
        Giocattolo g = { i, (rand() % MAXP) + 1 };
        printf("Elfo A: invio giocattolo #%d da %d kg\n", g.id, g.peso);
        write(w, &g, sizeof(g));
    }
    close(w);
    exit(0);
}

void elfoB(int r, int w) {
    Giocattolo g;
    while (read(r, &g, sizeof(g)) > 0) {
        printf("Elfo B: ricevuto #%d (%d kg)\n", g.id, g.peso);
        if (g.peso <= LIM) {
            printf("Elfo B: inoltro #%d\n", g.id);
            write(w, &g, sizeof(g));
        } else {
            printf("Elfo B: scarto #%d\n", g.id);
        }
    }
    close(r);
    close(w);
    exit(0);
}

void elfoC(int r) {
    Giocattolo g;
    int tot = 0, cnt = 0;
    while (read(r, &g, sizeof(g)) > 0) {
        printf("Elfo C: ricevuto #%d (%d kg)\n", g.id, g.peso);
        tot += g.peso;
        cnt++;
    }
    close(r);
    printf("Peso totale della slitta: %d kg con %d giocattoli\n", tot, cnt);
    exit(0);
}

int main() {

    int ab[2], bc[2];
    pipe(ab);
    pipe(bc);

    pid_t a = fork();
    if (a == 0) {
        close(ab[0]);
        close(bc[0]); close(bc[1]);
        elfoA(ab[1]);
    }

    pid_t b = fork();
    if (b == 0) {
        close(ab[1]);
        close(bc[0]);
        elfoB(ab[0], bc[1]);
    }

    pid_t c = fork();
    if (c == 0) {
        close(ab[0]); close(ab[1]);
        close(bc[1]);
        elfoC(bc[0]);
    }

    close(ab[0]); close(ab[1]);
    close(bc[0]); close(bc[1]);

    waitpid(a, NULL, 0);
    waitpid(b, NULL, 0);
    waitpid(c, NULL, 0);
    return 0;
}
