#pragma once
#include "DebugUtils.h"    // This is the provided debug utility for logging
#include "TCollection.hpp" // This is your base class for collections
#include "TLinkedList.hpp" // This is your linked list implementation
#include <stdexcept>       // This is for throwing exceptions when needed

/**
 * @file   TStack.hpp
 * @brief  Dear student, this file contains the definition of the TStack class
 * template, which serves as a stack implementation for storing elements of type
 * T. Be aware that this stack is implemented using a linked list, and it does
 * not own the data it stores. You will create this as a template class
 * typically holding methods for pushing, popping, peeking, and checking the
 * size of the stack. Please ask for help in Discord if you have any questions
 * or need assistance with the implementation.
 */

template <typename T> class TStack final : public TCollection {
  public:
    void Push(T *data) { m_list.Prepend(data); }

    T *Pop() { return m_list.RemoveAtIndex(0); }

    T *Peek() const { return m_list.GetAtIndex(0); }

    // Iterate top to bottom (LIFO)
    template <typename Action> void Iterate(Action action) const {
        m_list.Iterate(action);
    }

    int GetSize() const override { return m_list.GetSize(); }

    bool IsEmpty() const override { return m_list.IsEmpty(); }

    void Clear() override { m_list.Clear(); }

  private:
    TLinkedList<T> m_list{false}; // The linked list that will hold the stack
                                  // elements. It does not own the data.
};