#ifndef _SEGMENTED_DEQUE_
#define _SEGMENTED_DEQUE_
#define SEGMENTSIZE 64
#include <cstddef>

template <typename Q>
class Deque {
private:
    struct Segment
    {
        static const size_t segmentSize = SEGMENTSIZE;
        Q data[segmentSize];
    };
    Segment** segments;
    size_t segmentsArrayCapacity;
    int backSegment;
    int backIndex; // на самом деле backCount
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
    size_t newCapacity = segmentsArrayCapacity==0?4:segmentsArrayCapacity+=2;
    Segment** increased = new Segment*[newCapacity];
    for(int i=0;i<segmentCount;i++){
        increased[i]=segments[i];
    }
    for (size_t i = segmentCount; i < newCapacity; ++i) {
        increased[i] = nullptr;
    }
    delete[] segments;
    segments = increased;
    segmentsArrayCapacity = newCapacity;
//    std::cout<<"Segmented\n";
}


template <typename Q>
Deque<Q>::Deque()
    : segments(nullptr),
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
    for(int i=0;i<segmentCount;i++){
        delete[] segments[i];
    }
    delete[] segments;
}

template <typename Q>
int Deque<Q>::printDeque() const{
    if (segments == nullptr)
        return 0;
    std::cout<<"This is your Deque divided by segments:"<<std::endl;
    for(size_t i = frontSegment;i <=backSegment;i++){
        if (i == frontSegment && i == backSegment)
            for(size_t j = frontIndex;j<backIndex;j++)
                std::cout<<(int)(segments[i]->data[j])<<" ";
        if (i == frontSegment && i != backSegment)
            for(size_t j = frontIndex;j<SEGMENTSIZE;j++)
                std::cout<<(int)(segments[i]->data[j])<<" ";
        if (i != frontSegment && i == backSegment)
            for(size_t j = 0;j<backIndex;j++)
                std::cout<<(int)(segments[i]->data[j])<<" ";
        if (i != frontSegment && i != backSegment)
            for(size_t j = 0;j<SEGMENTSIZE;j++)
                std::cout<<(int)(segments[i]->data[j])<<" ";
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
    if (segments[backSegment] == nullptr) {
        segments[backSegment] = new Segment;
        ++segmentCount;
    }
    segments[backSegment]->data[backIndex] = value;
    ++backIndex;
    ++elementCount;
    if(backIndex == SEGMENTSIZE){
        ++backSegment;
        ++segmentCount;
        if (segments[backSegment] == nullptr) {
            segments[backSegment] = new Segment;
        }
        backIndex = 0;
    }
    
    return 1;
}

template <typename Q>
int Deque<Q>::popBack(){
    if(backIndex==0){
        if(backSegment==0)
            return 0;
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
    if(frontIndex==SEGMENTSIZE-1){
        if(frontSegment==segmentsArrayCapacity)
            return 0;
        frontSegment++;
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
        segments[frontSegment]->data[frontIndex] = value;
        return 1;
    }
    if(segmentsArrayCapacity<=backSegment+1){
        increaseSegmentsCapacity();  
    }
    if (segments[backSegment] == nullptr) {
        segments[backSegment] = new Segment;
    }
    
    ++backIndex;
    elementCount++;
    if(backIndex == SEGMENTSIZE){
        ++backSegment;
        ++segmentCount;
        if (segments[backSegment] == nullptr) {
            segments[backSegment] = new Segment;
        }
        backIndex = 0;
    }
    for(j=backSegment;j >= frontSegment;--j){
        int begin=SEGMENTSIZE-1,end=0;
        if(j==backSegment)
            begin=backIndex;
        if(j==frontSegment)
            end=frontIndex;
        for (i = begin; i >= end; i--) {
            if(i==0 && j>frontSegment){
                segments[j]->data[i] = segments[j-1]->data[SEGMENTSIZE-1];
            }
            else if(i==0 && j==frontSegment)
                break;
            else
                segments[j]->data[i] = segments[j]->data[i-1];
        }
    }
    segments[frontSegment]->data[frontIndex] = value;
    return 1;
}

template <typename Q>
Q& Deque<Q>::front(){
    static Q missing;
    if(elementCount==0)
        return missing;
    return segments[frontSegment]->data[frontIndex];
}

template <typename Q>
Q& Deque<Q>::back(){
    static Q missing;
    if(elementCount==0)
        return missing;
    return segments[backSegment]->data[backIndex-1];
}

template <typename Q>
int Deque<Q>::isEmpty() const{
    return elementCount==0?:0;
}

template <typename Q>
int Deque<Q>::size() const{
    int sizeOfDeque=0,end=SEGMENTSIZE,begin=0,i,j;
    for(j=frontSegment;j<=backSegment;j++){
        end=SEGMENTSIZE;
        begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            sizeOfDeque++;
        }
    }
    return sizeOfDeque;
}

template <typename Q>
int Deque<Q>::clear(){
    if(segments[backSegment]==nullptr)
        return -1;
    segmentCount=0;
    backIndex=0;
    frontIndex=0;
    frontSegment=0;
    backSegment=0;
    elementCount=0;
    segments[backSegment]->data[backIndex]=0;
    return 1;
}

template <typename Q>
size_t Deque<Q>::toArray(Q*& array){
    if(elementCount==0){
        Q* array = new Q[1];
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
            array[counter++]=segments[j]->data[i];
        }
    }
    
    return elementCount;
}

template <typename Q>
Deque<Q>::Deque(const Deque<Q>& other) : segments(nullptr),
    segmentCount(0),
    segmentsArrayCapacity(0),
    frontSegment(other.frontSegment),
    frontIndex(other.frontIndex),
    backSegment(other.backSegment),
    backIndex(other.backIndex),
    elementCount(other.elementCount){ int i,j;
    if (other.segments == nullptr || other.segmentsArrayCapacity == 0) {
        return;
    }
    while(segmentsArrayCapacity<=backSegment+1)
        increaseSegmentsCapacity();
    for(j=frontSegment;j<=backSegment;j++){
        if(segments[j]==nullptr)
            segments[j] = new Segment;
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            segments[j]->data[i]=other.segments[j]->data[i];
        }
    }
}

template <typename Q>
Deque<Q>& Deque<Q>::operator=(const Deque<Q>& other){
    int i,j;
    if(this==&other){
        return *this;
    }
    if (other.segments == nullptr || other.segmentsArrayCapacity == 0) {
        return *this;
    }
    segments = nullptr;
    segmentCount = 0;
    segmentsArrayCapacity = 0;
    frontSegment = other.frontSegment;
    frontIndex = other.frontIndex;
    backSegment = other.backSegment;
    backIndex = other.backIndex;
    elementCount = other.elementCount;
    while(segmentsArrayCapacity<=backSegment+1)
        increaseSegmentsCapacity();
    for(j=frontSegment;j<=backSegment;j++){
        if(segments[j]==nullptr)
            segments[j] = new Segment;
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            segments[j]->data[i]=other.segments[j]->data[i];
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
        if(segments[j]==nullptr)
            segments[j] = new Segment;
        int end=SEGMENTSIZE;
        int begin=0;
        if(j==frontSegment)
            begin=frontIndex;
        if(j==backSegment)
            end=backIndex;
        for (i = begin; i < end; i++) {
            if(indexCount==index)
                return segments[j]->data[i];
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