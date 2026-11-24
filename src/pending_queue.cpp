#include "pending_queue.h"
#include <stdexcept>

PendingQueue::~PendingQueue() 
{
    while(head_) 
    { 
        PendingNode* next=head_->next; 
        delete head_; 
        head_=next; 
    }
}
bool PendingQueue::contains(int index)
{
    for(PendingNode* n=head_ ; n ; n=n->next) 
    {
        if(n->requestIndex==index) 
           return true;
    }
    return false;
}
void PendingQueue::enqueue(int index)
{
    
    if(index<0) 
      throw std::invalid_argument("Negative request index");

    PendingNode* n=new PendingNode{index,nullptr};
    if(tail_) // Check if the queue is not empty
     tail_->next=n; 
    else 
     head_=n;

    tail_=n;
}
bool PendingQueue::remove(int index) 
{
    PendingNode* previous=nullptr;
    PendingNode* current=head_;
    while(current!=nullptr) 
    {
        if(current->requestIndex!=index) 
        {
            previous=current;
            current=current->next;
            continue; // means skip the rest part because the node has not yet been found
        }
        if(previous) //Normal Queue case, not the head node
          previous->next=current->next; 
        else //Meaning the head node is the one to be removed
          head_=current->next;

        if(tail_==current) // If the tail is to be deleted, update the tail pointer
          tail_=previous;

        delete current; 
        return true;
    }
    return false;
}
