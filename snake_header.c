#include "snake_header.h"

void printLastBit(uint8_t x){
    (x & 1) ? printf("%s",ON) : printf("%s",OFF);
}

void fill_board(void *x){ //fills the boart that is the CONN file with 0s 
    board *y = (board*)x;
    FILE *ptr1 = fopen(COMM, "w");
    fclose(ptr1);

    FILE *ptr = fopen(COMM,"a");
    for(int i=0;i<=height-1;i++){
        for(int j=0;j<=width-1;j++){
            y->pixel[i][j].pixel_=0;
            fputc('0',ptr);
        }
    }
    fclose(ptr);
    //printf("\nboard filled\n");
}

void print_board(void *x){
    board *y = (board*)x;
    char temp;
    FILE *ptr = fopen(COMM,"r");
    for(int k=0;k<=width+1;k++){
        printf(BOARDER);
    }
    /*printf("\n");
    for(int k=0;k<=width+1;k++){
        printf(BOARDER);
    }*/
    printf("\n");
    for(int i=0;i<=height-1;i++){
        printf(BOARDER);
        for(int j=0;j<=width-1;j++){
            y->pixel[i][j].pixel_= ( (temp = fgetc(ptr)) == '0') ? 0 : 1;
            printLastBit(y->pixel[i][j].pixel_);
        }
        printf(BOARDER);
        printf("\n");
    }
    for(int k=0;k<=width+1;k++){
        printf(BOARDER);
    }
    /*printf("\n");
    for(int k=0;k<=width+1;k++){
        printf(BOARDER);
    }*/
    printf("\n");
    fclose(ptr);}
    

void printBoardContinuously_(void *x){
    while(1){
        //system("clear");
        printf("\033[H\033[J");
        fflush(stdout);
        //printf("\nprcess 1\n");
        ((board*)x)->PrintBoard(x);
        usleep(REFRESHRATE);
    }
}

void read_data(void *x){
    board *y = (board*)x;
    FILE *ptr = fopen(COMM, "r");
    for(int i=0;i<=height-1;i++){
        for(int j=0;j<=width-1;j++){
            y->pixel[i][j].pixel_= ( fgetc(ptr) == '0') ? 0 : 1;
        }
    }
    fclose(ptr);
}

void write_data(void *x){ 
    board *y = (board*)x;
    char temp_file[]= "temp.txt";

    FILE *ptr1 = fopen(temp_file, "w");
    fclose(ptr1);

    FILE *ptr = fopen(temp_file,"a");
    for(int i=0;i<=height-1;i++){
        for(int j=0;j<=width-1;j++){
            ( (y->pixel[i][j].pixel_) == 0) ? fputc('0',ptr) : fputc('1',ptr);
        }
    }
    fclose(ptr);

    rename(temp_file, COMM);
    //printf("\nboard filled\n");
}

void startBoard(board *x){
    x->FillBoard = fill_board;
    x->PrintBoard = print_board;
    x->printBoardContinuously=printBoardContinuously_;
    x->ReadData=read_data;
    x->WriteData=write_data;
}
