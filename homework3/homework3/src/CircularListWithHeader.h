#ifndef CIRCULAR_LIST_WITH_HEADER_H
#define CIRCULAR_LIST_WITH_HEADER_H

#include <Chain.h>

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
    
    CircularListWithHeader(){
        head = new ChainNode<T>(T{}, nullptr);
        head->link = head;
        last = head;
    }

    void  InsertBack(const T& e){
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

#endif CIRCULAR_LIST_WITH_HEADER_H