#include "WagonStack.h"

const int WagonStack::DEFAULT_CAPACITY;

WagonStack::WagonStack()
    : data(nullptr), capacity(0), top(-1)
{
    // TODO: Allocate an array of DEFAULT_CAPACITY wagons. The stack is empty.
    capacity = DEFAULT_CAPACITY;
    top = -1;
    data = new int[capacity];
}

WagonStack::~WagonStack()
{
    // TODO: Free the array.
    delete []data;
}

WagonStack::WagonStack(const WagonStack &other)
    : data(nullptr), capacity(0), top(-1)
{
    // TODO: Deep copy: an array of its own with other.capacity elements and the same wagons.
    capacity = other.capacity;
    top = other.top;
    data = new int[capacity];
    for(int i = 0 ; i<=top ; i++){
        data[i] = other.data[i];
    }
}

WagonStack &WagonStack::operator=(const WagonStack &other)
{
    // TODO: Deep copy. The old array must not leak, and s = s must change nothing.
    if(this == &other)
        return *this;
    
    int* newArr = new int[other.capacity];
    for(int i = 0; i<=other.top ; i++){
        newArr[i] = other.data[i];
    }
    delete [] data;
    data = newArr;
    capacity = other.capacity;
    top = other.top;

    return *this;
}

bool WagonStack::isEmpty() const
{
    // TODO
    return top == -1;

}

int WagonStack::size() const
{
    // TODO
    return top + 1;
}

void WagonStack::resize(int newCapacity)
{
    // TODO: A new array of newCapacity elements with the same wagons at the same indices.
    //  Delete the old array.
    int *newArr = new int[newCapacity];
    for(int i = 0; i<=top; i++){
        newArr[i] = data[i];
    }
    delete [] data;
    capacity = newCapacity;
    data = newArr;
}

void WagonStack::push(int wagon)
{
    // TODO: If the array is full, resize(2 * capacity) first. Then put the wagon on top.
    if(top + 1 == capacity){
        resize(2*capacity);
    }
    data[top+1] = wagon;
    top++;

}

bool WagonStack::pop(int &out)
{
    // TODO: Return false if empty. Otherwise write the top wagon into out and remove it.

    if(top != -1){
        out = data[top--];
        return true;
    }else{
        return false;
    }
}

bool WagonStack::peek(int &out) const
{
    // TODO: Return false if empty. Otherwise write the top wagon into out.
    if(top != -1){
        out = data[top];
        return true;
    }else
        return false;

}

int WagonStack::get(int i) const
{
    // TODO: The i-th wagon from the BOTTOM (0 = bottom).

    return data[i];
}

int WagonStack::indexOf(int wagon) const
{
    // TODO: The position of the wagon from the BOTTOM, or -1 if it is not in the stack.
    if(top != -1){
        for(int i = 0 ;i<=top ; i++){
            if(data[i] == wagon){
                return i;
            }
        }
    }
    return -1;
}

void WagonStack::clear()
{
    // TODO: Remove all wagons. The capacity does not change.
    top = -1;
}
