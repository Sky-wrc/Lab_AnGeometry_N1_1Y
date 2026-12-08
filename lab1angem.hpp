#ifndef LAB_1_ANGEM_HPP
#define LAB_1_ANGEM_HPP


#include "stb_image_write.hpp"
#include "segmentedDeque.hpp"
#include <vector>
#include <cstring>

int makeImage(const std::vector<std::vector<unsigned char>>& matrix, int a,const char* fileName);
int drawLineBresenham(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd);
int drawLineDDA(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd);
int drawLineBresenhamWidened(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd);
int drawLineFromInput(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName, char lineAlgorithm);
int runScanLine(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName);
int drawClosedShape(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName, char lineAlgorithm);
int runFillShape(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName, char lineAlgorithm);
int runFloodFill4Connections(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName,int xFillPoint,int yFillPoint);
int runFloodFill8Connections(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName,int xFillPoint,int yFillPoint);
int runAutotests(std::vector<std::vector<unsigned char>>& matrix, int a);


void segmentedDequeAutotest();

#endif //LAB_1_ANGEM_HPP