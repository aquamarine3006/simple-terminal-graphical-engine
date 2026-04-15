#include "snake_header.h"
#include <signal.h>
void start_next_process_and_comeback()
{
    system("./startGame & echo $! > /temp/process_startGame.pid");
}

void handle_sigint(int sig)
{

    FILE *file = fopen("/temp/process_startGame.pid", "r");
    char content[20];
    int pid;
    fgets(content, sizeof(content), file);
    pid = atoi(content);
    kill(pid, SIGTERM);
    fclose(file);
}

void dummy(int sig)
{
    printf("\nhaha!");
}

int main(void)
{
    signal(SIGINT, handle_sigint);
    board new_board;
    startBoard(&new_board);
    new_board.FillBoard(&new_board);
    // new_board.PrintBoard(&new_board);
    start_next_process_and_comeback();
    // usleep(8000000);
    // new_board.PrintBoard(&new_board);
    new_board.printBoardContinuously(&new_board);
}
