#include <iostream>
#include "lab1angem.hpp"

bool confirm(const char* description) {
    std::cout << "\n" << description << "\nRun this test? (y/n): ";
    char answer = 'n';
    std::cin >> answer;
    return answer == 'y' || answer == 'Y';
}

void runLineTest(std::vector<std::vector<unsigned char>>& matrix, int a, const char* description, const char* file, int x0, int y0, int x1, int y1) {
    if (!confirm(description)) {
        return;
    }
    matrix.assign(a, std::vector<unsigned char>(a * 3, 255));
    drawLineBresenham(matrix, a, x0, y0, x1, y1);
    makeImage(matrix, a, file);
    std::cout << "Saved " << file << "\n";
}

int runAutotests(std::vector<std::vector<unsigned char>>& matrix, int a) {
    if (a < 9) {
        std::cout << "Image side must be at least 9 for these coordinates\n";
        return 0;
    }
    runLineTest(matrix, a, "1. Segment (0, 0)-(5, 2), first octant.", "test1_octant.png", 0, 0, 5, 2);
    runLineTest(matrix, a, "2. Segment (0, 2)-(5, 0), negative slope.", "test2_negative.png", 0, 2, 5, 0);
    runLineTest(matrix, a, "3. Segment (3, 0)-(3, 5), vertical.", "test3_vertical.png", 3, 0, 3, 5);
    runLineTest(matrix, a, "4. Segment (0, 3)-(5, 3), horizontal.", "test4_horizontal.png", 0, 3, 5, 3);
    runLineTest(matrix, a, "5. Segment (5, 0)-(0, 5), diagonal.", "test5_diagonal.png", 5, 0, 0, 5);
    if (confirm("6. Triangle (1, 1), (8, 1), (4, 6), fill.")) {
        matrix.assign(a, std::vector<unsigned char>(a * 3, 255));
        drawLineBresenham(matrix, a, 1, 1, 8, 1);
        drawLineBresenham(matrix, a, 8, 1, 4, 6);
        drawLineBresenham(matrix, a, 4, 6, 1, 1);
        char fileName[] = "test6_FilledShapeImage.png";
        runScanLine(matrix,a,fileName);
        std::cout<<"Saved: test6_FilledShapeImage.png\n";
    }
    return 1;
}