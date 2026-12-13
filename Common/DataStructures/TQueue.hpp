#pragma once
#include "TCollection.hpp" // This is your base class for collections
#include "TLinkedList.hpp" // This is your linked list implementation
#include "DebugUtils.h" // This is the provided debug utility for logging
#include <stdexcept> // This is for throwing exceptions when needed

/**
* @file   TQueue.hpp
* @brief  Dear student, this file contains the definition of the TQueue class template, which serves as a queue implementation for storing elements of type T.
*         Be aware that this queue is implemented using a linked list, and it does not own the data it stores.
*         You will create this as a template class typically holding methods for enqueueing, dequeueing, peeking, and checking the size of the queue.
*         Please ask for help in Discord if you have any questions or need assistance with the implementation.
*/

template<typename T>
class TQueue final : public TCollection {
  public:
    T *Dequeue() { return m_list.RemoveAtIndex(0); }
    void Enqueue(T *data) {
        m_list.Append(data);
    }
    T *Peek() const { return m_list.GetAtIndex(0); }

    int GetSize() const override { return m_list.GetSize(); }
    bool IsEmpty() const override { return m_list.IsEmpty(); }
    void Clear() override { m_list.Clear(); }

  private:
    TLinkedList<T> m_list{false}; // The linked list that will hold the queue
                                  // elements. It does not own the data.
};