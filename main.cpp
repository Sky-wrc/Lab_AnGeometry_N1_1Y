#include <iostream>
#include "lab1angem.hpp"

void printMenu(){
    std::cout << "\n1. draw a line using Bresenham's algorithm\n"
              << "2. draw a closed shape\n"
              << "3. run fill algorithm\n"
              << "4. run autotests\n"
              << "5. print image\n"
              << "6. clear image\n"
              << "0. exit program\n"
              << "Select: ";
}


int main(){
    std::cout << "Welcome to lab 1 in angem";
    int a = 128;
    char* fileName = new char[30];
    std::strcpy(fileName,"defaultImageName.png");
    std::vector<std::vector<unsigned char>> matrix(a, std::vector<unsigned char>(a*3,255));
    int choice = 0;
    while (true) {
        printMenu();
        //std::cout << "Enter a number from 1 to 6\n";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Enter a number from 0 to 5\n";
            continue;
        }
        switch (choice) {
            case 1: 
                drawLineFromInput(matrix,a,fileName,0); 
                break; //0=B,1=B+,2=DDA
            case 2: 
                drawClosedShape(matrix,a, fileName); 
                break;
            case 3: 
                runScanLine(matrix,a,fileName); 
                break;
            case 4: 
                runAutotests(matrix, a);
                break;
            case 5:
                makeImage(matrix,a,fileName);
                break;
            case 6: 
                matrix.assign(a, std::vector<unsigned char>(a*3,255));
                makeImage(matrix,a,fileName);
                break;
            case 0: 
                delete[] fileName; 
                return 0;
            default: std::cout << "Enter a number from 1 to 6\n";
                break;
        }
    }


    
    return 0;
}