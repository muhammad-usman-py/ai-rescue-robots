#pragma once

struct PendingNode 
{ 
    int requestIndex; 
    PendingNode* next; 
};
class PendingQueue 
{
    PendingNode* head_=nullptr;
    PendingNode* tail_=nullptr;
public:
    PendingQueue()=default;
    ~PendingQueue();
    PendingQueue(PendingQueue&)=delete; // delete copy constructor to prevent copying of the queue
    PendingQueue& operator=(PendingQueue&)=delete; // delete copy assignment operator to prevent copying of the queue
    void enqueue(int requestIndex);
    bool remove(int requestIndex);
    bool contains(int requestIndex);
    PendingNode* front()
    { 
        return head_; 
    }
};
