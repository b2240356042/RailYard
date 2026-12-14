#include "WagonQueue.h"

const int WagonQueue::DEFAULT_CAPACITY;

WagonQueue::WagonQueue()
    : data(nullptr), capacity(0), front(0), count(0)
{
    // TODO: Allocate an array of DEFAULT_CAPACITY wagons. The queue is empty, front = 0.
    capacity = DEFAULT_CAPACITY;
    data = new int[capacity];
    front = 0;
}

WagonQueue::~WagonQueue()
{
    // TODO: Free the array.
    delete [] data;
}

WagonQueue::WagonQueue(const WagonQueue &other)
    : data(nullptr), capacity(0), front(0), count(0)
{
    // TODO: Deep copy: an array of its own with other.capacity elements,
    //  the same wagons in the same order.
    capacity = other.capacity;
    data = new int[capacity];
    count = other.count;
    front = 0;
    for(int i = 0 ; i< count ; i++){
        data[i] = other.data[(other.front + i) % other.capacity];
    }
    
}

WagonQueue &WagonQueue::operator=(const WagonQueue &other)
{
    // TODO: Deep copy. The old array must not leak, and q = q must change nothing.
    if(this == &other)
        return *this;
    
    int* newArr = new int[other.capacity];
    for(int i = 0 ; i<other.count ; i++){
        newArr[i] = other.data[(other.front + i) % other.capacity];
    }
    delete [] data;
    data = newArr;
    capacity = other.capacity;
    count = other.count;
    front = 0;
    return *this;
}

bool WagonQueue::isEmpty() const
{
    // TODO
    return count == 0;
}

int WagonQueue::size() const
{
    // TODO
    return count;
}

void WagonQueue::resize(int newCapacity)
{
    // TODO: A new array of newCapacity elements. Copy the wagons IN QUEUE ORDER
    //  to indices 0 .. count-1 and set front = 0. Delete the old array.
    int * newArr = new int [newCapacity];
    for(int i = 0 ; i<count ; i++){
        newArr[i] = data[(front + i) % capacity];
    }
    delete []data;
    front = 0;
    data = newArr;
    capacity = newCapacity;
}

void WagonQueue::enqueue(int wagon)
{
    // TODO: If the array is full, resize(2 * capacity) first.
    //  Then write the wagon at (front + count) % capacity.
    if(count == capacity)
        resize(2*capacity);
    
    data[(front + count) % capacity] = wagon;
    count++;
}

bool WagonQueue::dequeue(int &out)
{
    // TODO: Return false if empty. Otherwise write the front wagon into out
    //  and move front one step (circularly).
    if(count == 0)
        return false;
    out = data[front];
    front = (front + 1) % capacity;
    count--;
    return true;
}

bool WagonQueue::peek(int &out) const
{
    // TODO: Return false if empty. Otherwise write the front wagon into out.
    if(count == 0)
        return false;
    out = data[front];
    return true;
}

int WagonQueue::get(int i) const
{
    // TODO: The i-th wagon from the FRONT (0 = front).
    return data[(front + i ) % capacity];
}

int WagonQueue::indexOf(int wagon) const
{
    // TODO: The position of the wagon from the FRONT, or -1 if it is not in the queue.
    if(count != 0){
        for(int i = 0 ; i<count ; i++){
            if(data[(front + i) % capacity] == wagon){
                return i;
            }
        }
    }
    return -1;
    
}

void WagonQueue::clear()
{
    // TODO: count = 0 and front = 0. The capacity does not change.
    count = 0;
    front = 0;
}
