#ifndef CHAIN_H
#define CHAIN_H
#include <utility>
#include <type_traits>

using namespace std;

template <class T> class Chain;
template <class T, bool readOnly = false> class ChainIterator;
template <class T> class CircularListWithHeader;

template <class T>
class ChainNode{
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class ChainIterator<T, true>;
    friend class CircularListWithHeader<T>;

private:
    T data;
    ChainNode<T>* link;

    ChainNode(const T& e, ChainNode<T>* next)
        : data(e), link(next){}
};

template <class T, bool readOnly>
class ChainIterator{
    using Value = conditional_t<readOnly, const T, T>;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr){
        current = startNode;
    }

    Value& operator*() const{
        return current->data;
    }

    Value* operator->() const{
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