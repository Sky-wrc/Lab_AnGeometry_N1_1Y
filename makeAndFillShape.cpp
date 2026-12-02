#include <iostream>
#include "lab1angem.hpp"


int drawClosedShape(std::vector<std::vector<unsigned char>>& matrix,int a,char* fileName) {
    int count = 0;
    std::cout << "Enter the number of vertices\n";
    std::cin >> count;
    if (count < 3) {
        std::cout << "A closed shape needs at least 3 vertices\n";
        return 0;
    }
    std::vector<int> x(count), y(count);
    std::cout << "Enter " << count << " points as x y\n";
    for (int i = 0; i < count; ++i) {
        std::cin >> x[i] >> y[i];
    }
    for (int i = 0; i < count - 1; ++i) {
        drawLineBresenham(matrix,a, x[i], y[i], x[i + 1], y[i + 1]);
    }
    drawLineBresenham(matrix,a, x[count - 1], y[count - 1], x[0], y[0]);
    std::strcpy(fileName, "ClosedShapeImage.png");
    makeImage(matrix, a, fileName);
    return 1;
}

int runScanLine(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName){
    std::vector<int> fakeStack(10);
    int i,count=0,j;
    bool inLine=0;
    for(i=0;i<a;i++){
        for(j=0;j<a-1;j++){
            if(matrix[i][j*3+1]==0){
                inLine=1;
            }
            if(inLine==1 && matrix[i][j*3+1]!=0){
                fakeStack[count++]=j-1;
                fakeStack[count++]=i;
                inLine = 0;
            }
        }
        if(count>=4){
            drawLineBresenham(matrix,a,fakeStack[0],fakeStack[1],fakeStack[2],fakeStack[3]);
        }
        count = 0;
        fakeStack.assign(10,0);
    }
    std::strcpy(fileName, "FilledShapeImage.png");
    makeImage(matrix, a, fileName);
    return 1;
}