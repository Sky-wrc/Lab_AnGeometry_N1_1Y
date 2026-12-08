#include <iostream>
#include "lab1angem.hpp"


int drawClosedShape(std::vector<std::vector<unsigned char>>& matrix,int a,char* fileName,char lineAlgorithm) {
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
    if(lineAlgorithm==0){
        for (int i = 0; i < count - 1; ++i) {
            drawLineBresenham(matrix,a, x[i], y[i], x[i + 1], y[i + 1]);
        }
        drawLineBresenham(matrix,a, x[count - 1], y[count - 1], x[0], y[0]);
    }
    else if(lineAlgorithm==1){
        for (int i = 0; i < count - 1; ++i) {
            drawLineBresenhamWidened(matrix,a, x[i], y[i], x[i + 1], y[i + 1]);
        }
        drawLineBresenhamWidened(matrix,a, x[count - 1], y[count - 1], x[0], y[0]);
    }
    std::strcpy(fileName, "ClosedShapeImage.png");
    makeImage(matrix, a, fileName);
    return 1;
}

int runFillShape(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName, char lineAlgorithm){
    switch(lineAlgorithm){
        case 0:
        {
            runScanLine(matrix,a,fileName);
            std::strcpy(fileName, "FilledScanLineShapeImage.png");
            makeImage(matrix, a, fileName);
            break;
        }
        case 1:
        {
            int xFillPoint,yFillPoint;
            std::cout<<"Enter unsigned integer coordinates [0,"<<a-1<<"] separated with space x, y - fill point:\n";
            std::cin >> xFillPoint >> yFillPoint;
            runFloodFill4Connections(matrix,a,fileName,xFillPoint,yFillPoint);
            std::strcpy(fileName, "Filled4-ConnectedFloodFillShapeImage.png");
            makeImage(matrix,a,fileName);
            break;
        }
        case 2:
        {
            int xFillPoint,yFillPoint;
            std::cout<<"Enter unsigned integer coordinates [0,"<<a-1<<"] separated with space x, y - fill point:\n";
            std::cin >> xFillPoint >> yFillPoint;
            runFloodFill8Connections(matrix,a,fileName,xFillPoint,yFillPoint);
            std::strcpy(fileName, "Filled8-ConnectedFloodFillShapeImage.png");
    makeImage(matrix,a,fileName);
            break;
        }
    }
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
    
    return 1;
}

int runFloodFill4Connections(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName,int xFillPoint,int yFillPoint){ // 4
    unsigned char mainColour = matrix[yFillPoint][xFillPoint*3+1];
    unsigned char fillColour = 0;
    matrix[yFillPoint][xFillPoint*3+1] = fillColour;
    Deque<unsigned char> stack;
    const int moves[8] = {1,0, 0,1, -1,0, 0,-1};
    stack.pushBack(yFillPoint);
    stack.pushBack(xFillPoint);
    //std::cout<<"Enter nothing\n";
    while(stack.isEmpty()==0){
        int x = stack.back();
        stack--;
        int y = stack.back();
        stack--;
        for(int i=0;i<8;i+=2){
            int newX=x + moves[i];
            int newY=y + moves[i+1];
            if(newX<0 || newY<0 || newX>=a || newY>=a)
                continue;
            if(matrix[newY][newX*3+1] != mainColour)
                continue;
            matrix[newY][newX*3+1] = fillColour;
            stack+=newY;
            stack+=newX;
        }
    }
    return 1;
}

int runFloodFill8Connections(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName,int xFillPoint,int yFillPoint){ // 8
    unsigned char mainColour = matrix[yFillPoint][xFillPoint*3+1];
    unsigned char fillColour = 0;
    matrix[yFillPoint][xFillPoint*3+1] = fillColour;
    Deque<unsigned char> stack;
    const int moves[16] = {1,0, 1,1, 0,1, -1,1, -1,0, -1,-1, 0,-1, 1,-1};
    stack.pushBack(yFillPoint);
    stack.pushBack(xFillPoint);
    //std::cout<<"Enter nothing\n";
    while(stack.isEmpty()==0){
        int x = stack.back();
        stack--;
        int y = stack.back();
        stack--;
        for(int i=0;i<16;i+=2){
            int newX=x + moves[i];
            int newY=y + moves[i+1];
            if(newX<0 || newY<0 || newX>=a || newY>=a)
                continue;
            if(matrix[newY][newX*3+1] != mainColour)
                continue;
            matrix[newY][newX*3+1] = fillColour;
            stack+=newY;
            stack+=newX;
        }
    }
    
    return 1;
}