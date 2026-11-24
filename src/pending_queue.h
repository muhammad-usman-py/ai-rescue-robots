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
    PendingQueue(PendingQueue&)=delete;
    PendingQueue& operator=(PendingQueue&)=delete;
    void enqueue(int requestIndex);
    bool remove(int requestIndex);
    bool contains(int requestIndex);
    PendingNode* front()
    { 
        return head_; 
    }
};
