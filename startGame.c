#include "snake_header.h"

int main(void){
    board y;
    startBoard(&y);
    y.ReadData(&y);

    for(int i=0;i<=height-1;i++){
        for(int j=0;j<=width-1;j++){
            y.pixel[i][j].pixel_= 1;
            y.WriteData(&y);
            usleep(REFRESHRATE);
            if (i==height-1 && j==width-1){
                for(j=width-1;j>=0;j--){
                    for(i=height-1;i>=0;i--){
                        y.pixel[i][j].pixel_= 0;
                        y.WriteData(&y);
                        usleep(REFRESHRATE);
                    }
                }
            }
        }
    }

}
