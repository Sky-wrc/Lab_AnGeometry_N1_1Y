#include <iostream>
#include "lab1angem.hpp"

void printMenu(){
    std::cout << "\n1. draw a line\n"
              << "2. draw a closed shape\n"
              << "3. run fill algorithm\n"
              << "4. run autotests\n"
              << "5. print image\n"
              << "6. clear image\n"
              << "7. run segmented deque autotest\n"
              << "0. exit program\n"
              << "Select: ";
}

int chooseLineAlgorithm() {
    std::cout << "\nLine algorithm:\n"
              << "0. drawLineBresenham\n"
              << "1. drawLineBresenhamWidened\n"
              << "2. DDA\n"
              << "Select: ";
    int algorithm;
    if (!(std::cin >> algorithm)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    if (algorithm < 0 || algorithm > 2) {
        std::cout << "Enter a number from 0 to 2\n";
        return -1;
    }
    return algorithm;
}

int chooseFillAlgorithm() {
    std::cout << "\nFill algorithm:\n"
              << "0. runScanLine\n"
              << "1. runFloodFill, 4-connected\n"
              << "2. runFloodFill, 8-connected\n"
              << "Select: ";
    int algorithm;
    if (!(std::cin >> algorithm)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    if (algorithm < 0 || algorithm > 2) {
        std::cout << "Enter a number from 0 to 2\n";
        return -1;
    }
    return algorithm;
}

int main(){
    std::cout << "Welcome to lab 1 in angem";
    int a = 128;
    int algorithm;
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
            std::cout << "Enter a number from 0 to 7\n";
            continue;
        }
        switch (choice) {
            case 1:
                algorithm = chooseLineAlgorithm();
                if(algorithm!=-1)
                    drawLineFromInput(matrix,a,fileName,algorithm); 
                break; //0=B,1=B+,2=DDA
            case 2: 
                algorithm = chooseLineAlgorithm();
                if(algorithm!=-1)
                    drawClosedShape(matrix,a, fileName,algorithm); 
                break;
            case 3:
                algorithm = chooseFillAlgorithm();
                if(algorithm!=-1) //0=SL,1=FF4,2=FF8
                    runFillShape(matrix,a,fileName,algorithm); 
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
            case 7:
                segmentedDequeAutotest();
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

