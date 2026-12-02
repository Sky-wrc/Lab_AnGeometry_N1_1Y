#ifndef LAB_1_ANGEM_HPP
#define LAB_1_ANGEM_HPP


#include "stb_image_write.hpp"
#include <vector>
#include <cstring>

int makeImage(const std::vector<std::vector<unsigned char>>& matrix, int a,const char* fileName);
int drawLineBresenham(std::vector<std::vector<unsigned char>>& matrix, int a, int xStart, int yStart, int xEnd, int yEnd);
int drawLineFromInput(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName, char lineAlgorithm);
int runScanLine(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName);
int drawClosedShape(std::vector<std::vector<unsigned char>>& matrix, int a, char* fileName);
int runAutotests(std::vector<std::vector<unsigned char>>& matrix, int a);

#endif //LAB_1_ANGEM_HPP