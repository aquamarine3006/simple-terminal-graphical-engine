#include<stdio.h>
#include<inttypes.h>
#include<stdlib.h>
#include<unistd.h>
#define width 32
#define height 32
#define REFRESHRATE 10000
#define ON "██"
#define OFF "  "
#define BOARDER "██"
#define COMM "communication.txt"


typedef struct {
    struct pixels{
    uint8_t pixel_:1;
    } pixel[width][height];
    void (*FillBoard)(void*);
    void (*PrintBoard)(void*);
    void (*printBoardContinuously)(void*);
    void (*ReadData)(void*);
    void (*WriteData)(void*);
}board;

void printLastBit(uint8_t);
void fill_board(void*);
void print_board(void*);
void printBoardContinuously_(void*);
void startBoard(board*);
void read_data(void*);
void write_data(void*);
