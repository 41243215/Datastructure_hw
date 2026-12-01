#ifndef CHAIN_H
#define CHAIN_H
#include <algorithm>

using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class ConstChainIterator;
template <class T> class CircularListWithHeader;

template <class T>
class ChainNode{
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class ConstChainIterator<T>;
    friend class CircularListWithHeader<T>;

private:
    T data;
    ChainNode<T>* link;

    ChainNode(const T& e, ChainNode<T>* next)
        : data(e), link(next){}
};

template <class T>
class ChainIterator{
public:
    ChainIterator(ChainNode<T>* startNode = nullptr){
        current = startNode;
    }

    T& operator*() const{
        return current->data;
    }

    T* operator->() const{
        return &current->data;
    }

    ChainIterator& operator++(){
        current = current->link;
        return *this;
    }

    ChainIterator operator++(int){
        ChainIterator old = *this;
        current = current->link;
        return old;
    }

    bool operator==(const ChainIterator& right) const{
        return current == right.current;
    }

    bool operator!=(const ChainIterator& right) const{
        return !(*this == right);
    }


private:
    ChainNode<T>* current;
};



template <class T>
class ConstChainIterator{
public:
    ConstChainIterator(const ChainNode<T>* startNode = nullptr){
        current = startNode;
    }

    const T& operator*() const{
        return current->data;
    }

    const T* operator->() const{
        return &current->data;
    }

    ConstChainIterator& operator++(){
        current = current->link;
        return *this;
    }

    ConstChainIterator operator++(int){
        ConstChainIterator old = *this;
        current = current->link;
        return old;
    }

    bool operator==(const ConstChainIterator& right) const{
        return current == right.current;
    }

    bool operator!=(const ConstChainIterator& right) const{
        return !(*this == right);
    }


private:
    const ChainNode<T>* current;
};

template <class T>
class Chain{
public:
    using iterator = ChainIterator<T>;

    iterator Begin(){
        return iterator(first);
    }

    iterator End(){
        return iterator(nullptr);
    }

    Chain(){
        first = nullptr;
    }

    void InsertFront(const T& e){
        first = new ChainNode<T>(e, first);
    }

    Chain(const Chain& other) : Chain(){
        const ChainNode<T>* current = other.first;
        ChainNode<T>* last = nullptr;

        while(current != nullptr){
            ChainNode<T>* newNode = new ChainNode<T>(current->data, nullptr);

            if(last == nullptr){
                first = newNode;
            }
            else{
                last->link = newNode;
            }

            last = newNode;
            current = current->link;
        }
    }

    Chain& operator=(const Chain& other){
        if(this != &other){
            Chain temp(other);
            swap(first, temp.first);
        }
        return *this;
    }

    ~Chain(){
        while(first != nullptr){
            ChainNode<T>* current = first;
            first = first->link;
            delete current;
        }
    }

private:
    ChainNode<T>* first;
};

#endif