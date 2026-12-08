#include <iostream>
#include <math.h>
#include "lab1angem.hpp"


int drawLineFromInput(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName, char lineAlgorithm) { //0=B,1=B+,2=DDA
    int xStart, yStart, xEnd, yEnd;
    std::cout<<"Enter unsigned integer coordinates [0,"<<a-1<<"] separated with space xStart, yStart, xEnd, yEnd:\n";
    std::cin >> xStart >> yStart >> xEnd >> yEnd;
    switch(lineAlgorithm){
        case 0:
        {
            drawLineBresenham(matrix,a, xStart, yStart, xEnd, yEnd);
            std::strcpy(fileName, "BresenhamLineImage.png");
            makeImage(matrix, a, fileName);
            break;
        }
        case 1:
        {
            drawLineBresenhamWidened(matrix,a, xStart, yStart, xEnd, yEnd);
            std::strcpy(fileName, "BresenhamLineWidenedImage.png");
            makeImage(matrix, a, fileName);
            break;
        }
        case 2:
        {
            drawLineDDA(matrix,a, xStart, yStart, xEnd, yEnd);
            std::strcpy(fileName, "DDALineImage.png");
            makeImage(matrix, a, fileName);
            break;
        }
    }
    return 1;
}


int drawLineBresenham(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd){
    matrix[yStart][3*xStart+1] = 0;
    matrix[yEnd][3*xEnd+1] = 0;
    int dx = abs(xEnd-xStart);
    int dy = abs(yEnd-yStart);
    int xCur = xStart,yCur = yStart;
    int stepX = xStart < xEnd ? 1 : -1;
    int stepY = yStart < yEnd ? 1 : -1;
    int P = dx - dy;
    while(true){
        matrix[yCur][3*xCur+1] = 0;

        if (xCur == xEnd && yCur == yEnd) {
            break;
        }
        int Pk = P;
        if(Pk*2 + dy > 0){
            P -= dy;
            xCur = xCur + stepX;
        }
        if(Pk*2 - dx < 0){
            yCur = yCur + stepY;
            P += dx;
        }
    }
    return 1;
}

int drawLineBresenhamWidened(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd){
    matrix[yStart][3*xStart+1] = 0;
    matrix[yEnd][3*xEnd+1] = 0;
    int dx = abs(xEnd-xStart);
    int dy = abs(yEnd-yStart);
    int xCur = xStart,yCur = yStart;
    int stepX = xStart < xEnd ? 1 : -1;
    int stepY = yStart < yEnd ? 1 : -1;
    int P = dx - dy;
    int widener = 0; //<2
    while(true){
        matrix[yCur][3*xCur+1] = 0;

        if (xCur == xEnd && yCur == yEnd) {
            break;
        }
        int Pk = P;
        if(Pk*2 + dy > 0){
            P -= dy;
            xCur = xCur + stepX;
            widener++;
        }
        if(Pk*2 - dx < 0){
            if(widener==1){
                matrix[yCur+stepY][3*(xCur-stepX)+1] = 0;
                
            }
            yCur = yCur + stepY;
            P += dx;
        }
        widener = 0;
    }
    return 1;
}

int drawLineDDA(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd){
    matrix[yStart][3*xStart+1] = 0;
    matrix[yEnd][3*xEnd+1] = 0;
    int dx = abs(xEnd-xStart);
    int dy = abs(yEnd-yStart);
    double nextX=xStart;
    double nextY=yStart;
    int stepsAmount = dx>=dy?dx:dy;
    if(stepsAmount==0)
        return 0;
    double xRatio = xStart < xEnd ? (double)dx/(double)stepsAmount : (double)dx/(double)stepsAmount*-1.0;
    double yRatio = yStart < yEnd ? (double)dy/(double)stepsAmount : (double)dy/(double)stepsAmount*-1.0;
    //std::cout<<stepsAmount<<" "<<xRatio<<" "<<yRatio<<"\n";
    for(int i=0;i<stepsAmount;i++){
        nextX+=xRatio;
        nextY+=yRatio;
        matrix[round(nextY)][3*round(nextX)+1] = 0;
    }
    return 1;
}