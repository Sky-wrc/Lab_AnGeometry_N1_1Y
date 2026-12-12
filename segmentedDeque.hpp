#ifndef _SEGMENTED_DEQUE_
#define _SEGMENTED_DEQUE_
#define SEGMENTSIZE 64
#include <iostream>
#include <cstddef>

template <typename Q>
class Deque {
private:
    Q** data;
    size_t segmentsArrayCapacity;
    int backSegment;
    int backIndex; // на самом деле backIndex+1
    int frontSegment;
    int frontIndex;
    size_t elementCount;
    int segmentCount;
    void increaseSegmentsCapacity();
public: 
    Deque();

    ~Deque();
    Q& front();
    Q& back();
    int pushBack(const Q& value);
    int pushFront(const Q& value);
    int popBack();
    int popFront();
    int isEmpty() const;
    int printDeque() const;
    int debugPrint() const;
    int size() const;
    int clear();
    size_t toArray(Q*& array);
    Deque(const Deque& other);
    Deque& operator=(const Deque& other);
    int operator+=(const Q& value);
    int operator--(int);
    Q& operator[](const size_t index);
};

template <typename Q>
void Deque<Q>::increaseSegmentsCapacity(){ 
    size_t newCapacity = segmentsArrayCapacity==0?4:segmentsArrayCapacity*2;
    Q** increased = new Q*[newCapacity];
    for(int i=0;i<newCapacity;i++)
        increased[i]=nullptr;
    if (data != nullptr) {
        for (size_t i = 0; i < segmentsArrayCapacity; ++i)
            increased[i] = data[i];
        delete[] data;
    }
    data = increased;
    segmentsArrayCapacity = newCapacity;
}

template <typename Q>
Deque<Q>::Deque()
    : data(nullptr),
    segmentCount(0),
    segmentsArrayCapacity(0),
    frontSegment(0),
    frontIndex(0),
    backSegment(0),
    backIndex(0),
    elementCount(0) {
    increaseSegmentsCapacity();
}

template <typename Q>
Deque<Q>::~Deque(){
    for(int j=frontSegment;j<=backSegment;j++){
        delete[] data[j];
    }
    delete[] data;
}

template <typename Q>
int Deque<Q>::isEmpty() const{
    return elementCount==0?1:0;
}

template <typename Q>
int Deque<Q>::size() const{
    return elementCount;
}

template <typename Q>
int Deque<Q>::printDeque() const{
    if (data[backSegment] == nullptr)
        return 0;
    std::cout<<"This is your Deque divided by segments:"<<std::endl;
    for(size_t i = frontSegment;i <=backSegment;i++){
        if (i == frontSegment && i == backSegment)
            for(size_t j = frontIndex;j<backIndex;j++)
                std::cout<<(int)(data[i][j])<<" ";
        if (i == frontSegment && i != backSegment)
            for(size_t j = frontIndex;j<SEGMENTSIZE;j++)
                std::cout<<(int)(data[i][j])<<" ";
        if (i != frontSegment && i == backSegment)
            for(size_t j = 0;j<backIndex;j++)
                std::cout<<(int)(data[i][j])<<" ";
        if (i != frontSegment && i != backSegment)
            for(size_t j = 0;j<SEGMENTSIZE;j++)
                std::cout<<(int)(data[i][j])<<" ";
        if(i==backSegment && backIndex==0)
            continue;
        std::cout<<"\n";
    }
    return 1;
}

template <typename Q>
int Deque<Q>::debugPrint() const{
    std::cout<<"segments array capacity now "<<segmentsArrayCapacity<<" and frontSegment and backSegment "<<backSegment<<" "<<frontSegment<<"\n";
    std::cout<<"The amount of segments now is "<<segmentCount<<"\n";
    std::cout<<"The amount of elements now is "<<elementCount<<" and frontIndex and backIndex "<<frontIndex<<" "<<backIndex<<"\n";
    
    return 1;
}

template <typename Q>
int Deque<Q>::pushBack(const Q& value){
    
    if(segmentsArrayCapacity<=backSegment+1){
        increaseSegmentsCapacity();  
    }
    if (data[backSegment] == nullptr) {
        data[backSegment] = new Q[SEGMENTSIZE];
        ++segmentCount;
    }
    data[backSegment][backIndex] = value;
    ++backIndex;
    ++elementCount;
    if(backIndex == SEGMENTSIZE){
        ++backSegment;
        ++segmentCount;
        if (data[backSegment] == nullptr) {
            data[backSegment] = new Q[SEGMENTSIZE];
        }
        backIndex = 0;
    }
    
    return 1;
}

template <typename Q>
int Deque<Q>::popBack(){
    if(backIndex==0){
        if(backSegment==0){
            clear();
            return 0;
        }
        data[backSegment] = nullptr;
        --backSegment;
        --segmentCount;
        backIndex=SEGMENTSIZE-1;
        elementCount--;
    }
    else{
        backIndex--;
        elementCount--;
    }
    return 1;
}

template <typename Q>
int Deque<Q>::popFront(){
    if(elementCount==0)
        return 0;
    if(frontIndex==SEGMENTSIZE-1){
        if(frontSegment==segmentsArrayCapacity){
            clear();
            return 0;
        }
        data[frontSegment] = nullptr;
        frontSegment++;
        elementCount--;
        segmentCount--;
        frontIndex=0;
    }
    else{
        frontIndex++;
        elementCount--;
    }
    return 1;
}


template <typename Q>
int Deque<Q>::pushFront(const Q& value){
    int i,j;
    if (frontIndex > 0) {
        --frontIndex;
        elementCount++;
        data[frontSegment][frontIndex] = value;
        return 1;
    }
    if(segmentsArrayCapacity<=backSegment+1){
        increaseSegmentsCapacity();  
    }
    if (data[backSegment] == nullptr) {
        data[backSegment] = new Q[SEGMENTSIZE];
    }
    
    ++backIndex;
    elementCount++;
    if(backIndex == SEGMENTSIZE){
        ++backSegment;
        ++segmentCount;
        if (data[backSegment] == nullptr) {
            data[backSegment] = new Q[SEGMENTSIZE];
        }
        backIndex = 0;
    }
    if(elementCount==0){
        data[backSegment][frontIndex] = value;
    }
    for(j=backSegment;j >= frontSegment;--j){
        int begin=SEGMENTSIZE-1,end=0;
        if(j==backSegment)
            begin=backIndex;
        if(j==frontSegment)
            end=frontIndex;
        for (i = begin; i >= end; i--) {
            if(i==0 && j>frontSegment){
                data[j][i] = data[j-1][SEGMENTSIZE-1];
            }
            else if(i==0 && j==frontSegment)
                break;
            else
                data[j][i] = data[j][i-1];
        }
    }
    data[frontSegment][frontIndex] = value;
    return 1;
}

template <typename Q>
Q& Deque<Q>::front(){
    static Q missing;
    if(elementCount==0)
        return missing;
    return data[frontSegment][frontIndex];
}

template <typename Q>
Q& Deque<Q>::back(){
    static Q missing;
    if(elementCount==0)
        return missing;
    return data[backSegment][backIndex-1];
}

template <typename Q>
int Deque<Q>::clear(){
    if(data[backSegment]==nullptr)
        return -1;
    segmentCount=0;
    backIndex=0;
    frontIndex=0;
    frontSegment=0;
    backSegment=0;
    elementCount=0;
    return 1;
}

template <typename Q>
size_t Deque<Q>::toArray(Q*& array){
    if(elementCount==0){
        array = new Q[1];
        array[0] = 0;
        return 0;
    }
    array = new Q[elementCount];
    int i,j,counter=0;
    for(j=frontSegment;j<=backSegment;j++){
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            array[counter++]=data[j][i];
        }
    }
    
    return elementCount;
}

template <typename Q>
Deque<Q>::Deque(const Deque<Q>& other) : data(nullptr),
    segmentsArrayCapacity(0),
    frontSegment(other.frontSegment),
    frontIndex(other.frontIndex),
    backSegment(other.backSegment),
    backIndex(other.backIndex),
    segmentCount(other.segmentCount),
    elementCount(other.elementCount){ int i,j;
    if (other.data == nullptr || other.segmentsArrayCapacity == 0) {
        return;
    }
    while(segmentsArrayCapacity<=backSegment+1)
        increaseSegmentsCapacity();
    for(j=frontSegment;j<=backSegment;j++){
        if(data[j]==nullptr)
            data[j] = new Q[SEGMENTSIZE];
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            data[j][i]=other.data[j][i];
        }
    }
}

template <typename Q>
Deque<Q>& Deque<Q>::operator=(const Deque<Q>& other){
    int i,j;
    if(this==&other){
        return *this;
    }
    if (other.data == nullptr || other.segmentsArrayCapacity == 0) {
        return *this;
    }
    data = nullptr;
    segmentsArrayCapacity = 0;
    frontSegment = other.frontSegment;
    frontIndex = other.frontIndex;
    backSegment = other.backSegment;
    backIndex = other.backIndex;
    elementCount = other.elementCount;
    segmentCount= other.segmentCount;
    while(segmentsArrayCapacity<=backSegment+1)
        increaseSegmentsCapacity();
    for(j=frontSegment;j<=backSegment;j++){
        if(data[j]==nullptr)
            data[j] = new Q[SEGMENTSIZE];
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            data[j][i]=other.data[j][i];
        }
    }

    return *this;
}

template <typename Q>
Q& Deque<Q>::operator[](const size_t index){
    size_t indexCount = 0;
    static Q missing;
    int i,j;
    if(elementCount-1<index)
        return missing;
    for(j=frontSegment;j<=backSegment;j++){
        if(data[j]==nullptr)
            data[j] = new Q[SEGMENTSIZE];
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            if(indexCount==index)
                return data[j][i];
            indexCount++;
        }
    }
    return missing;
}

template <typename Q>
int Deque<Q>::operator+=(const Q& value){
    return this->pushBack(value);
}

template <typename Q>
int Deque<Q>::operator--(int){
    return this->popBack();
}

#endif //_SEGMENTED_DEQUE_