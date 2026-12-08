#include <iostream>
#include "lab1angem.hpp"

void segmentedDequeAutotest(){
    Deque<unsigned char> dek;
    std::cout<<"Successfully created segmented deque\n";
    std::cout<<"Is deque empty now(1/0) : "<<dek.isEmpty()<<std::endl;

    dek.pushBack((unsigned char)10);
    dek.pushBack((unsigned char)12);
    dek.pushBack((unsigned char)1);
    dek.pushBack((unsigned char)128);
    dek.pushBack((unsigned char)123);
    dek+=(unsigned char)(0);
    std::cout<<"Successfully added "<<dek.size()<<" values\n";
    dek.printDeque();
    dek--;
    std::cout<<"Successfully popped 1 value from back\n";
    dek.printDeque();
    dek.popFront();
    dek.popFront();
    std::cout<<"Successfully popped 2 values from front\n";
    dek.printDeque();
    std::cout<<"Successfully added 2 values to front\n";
    dek.pushFront((unsigned char)200);
    dek.pushFront((unsigned char)254);
    
    dek.printDeque();
    dek.pushFront((unsigned char)222);
    std::cout<<"Successfully added 1 value to front\n";
    dek.printDeque();
    unsigned char* arrayIWant = nullptr;
    size_t ml = dek.toArray(arrayIWant);
    std::cout<<"Array was created from Deque with length = "<<ml<<" and here it is:"<<std::endl;
    for(int i=0;i<ml;i++)
        std::cout<<(int)arrayIWant[i]<<" ";
    std::cout<<"\nThis is front element now: "<<(int)(dek.front())<<std::endl;
    std::cout<<"This is back element now: "<<(int)(dek.back())<<std::endl;
    std::cout<<"Is deque empty now(1/0) : "<<dek.isEmpty()<<std::endl;
    std::cout<<"Element with index 1 from deque: "<<(int)dek[1]<<std::endl;
    std::cout<<"Element with index 0 from deque: "<<(int)dek[0]<<std::endl;


    Deque<unsigned char> dek2(dek);
    std::cout<<"Successfully copied deque: ";
    dek2.printDeque();
    Deque<unsigned char> dek3;
    dek3 = dek2;
    std::cout<<"Created new deque and copied with previous deque: ";
    dek3.printDeque();
    Deque<Deque<unsigned char>> dek4;
    dek4+=dek2;
    dek4+=dek3;
    std::cout<<"Created new deque that consists of 2 copies of previous deque: \n";
    std::cout<<"1)"<<(dek4[0]).printDeque();
    std::cout<<"2)"<<(dek4[1]).printDeque();

    dek.clear();
    std::cout<<"Deque was cleared\n";
    std::cout<<"Is deque empty now(1/0) : "<<dek.isEmpty()<<std::endl;
    std::cout<<"Array was created from Deque with length = "<<dek.toArray(arrayIWant)<<std::endl;

    //dek.printDeque();


    
    delete[] arrayIWant;
    std::cout<<"This is the end of autotest.\n";
    return;
}