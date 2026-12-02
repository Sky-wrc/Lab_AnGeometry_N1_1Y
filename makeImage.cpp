#include <iostream>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "lab1angem.hpp"

int makeImage(const std::vector<std::vector<unsigned char>>& matrix, int a, const char* fileName){
    std::vector<unsigned char> pixels(a*a*3);
    int k=0;
    for(int j=0;j<a;j++)
        for(int i=0;i<a*3;i++){
            pixels[k]=matrix[j][i];
            k++;
        }
    stbi_write_png(fileName, a, a, 3, pixels.data(), a * 3);
    return 1;
}