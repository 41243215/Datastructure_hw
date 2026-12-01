#ifndef CIRCULAR_LIST_WITH_HEADER_H
#define CIRCULAR_LIST_WITH_HEADER_H

#include "Chain.h"
#include <algorithm>

using namespace std;

template <class T>
class CircularListWithHeader{
public:
    using Iterator = ChainIterator<T>;

    Iterator begin(){
        return Iterator(head->link);
    }

    Iterator end(){
        return Iterator(head);
    }

    using ConstIterator = ConstChainIterator<T>;

    ConstIterator begin() const{
        return ConstIterator(head->link);
    }

    ConstIterator end() const{
        return ConstIterator(head);
    }
    
    CircularListWithHeader(){
        head = new ChainNode<T>(T{}, nullptr);
        head->link = head;
        last = head;
    }

    CircularListWithHeader(const CircularListWithHeader& other)
        : CircularListWithHeader(){
        const ChainNode<T>* current = other.head->link;

        while(current != other.head){
            InsertBack(current->data);
            current = current->link;
        }
    }

    CircularListWithHeader& operator=(const CircularListWithHeader& other){
        if(this != &other){
            CircularListWithHeader temp(other);
            swap(head, temp.head);
            swap(last, temp.last);
        }
        return *this;
    }

    void InsertBack(const T& e){
        ChainNode<T>* newNode = new ChainNode<T>(e, head);
        last->link = newNode;
        last = newNode;
    }

    ~CircularListWithHeader(){
        while(head->link != head){
            ChainNode<T>* current = head->link;
            head->link = current->link;
            delete current;
        }
        delete head;
    }

private:
    ChainNode<T>* head;
    ChainNode<T>* last;
};

#endif