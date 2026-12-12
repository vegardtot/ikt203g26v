/**
* @file TNode.hpp
* @brief  Dear student, this file contains the definition of the TNode class template, which serves as a node in a doubly-linked list implementation for storing elements of type T.
*					You will create this as a template class typically holding data of type T and pointers to other nodes in the list. (you must choose if this is singel or double linked list)
*					Please ask for help in Discord if you have any questions or need assistance with the implementation.
*/

template<typename T>
class TNode {
  public:
    TNode(T *data = nullptr) { this->data = data; }

    T *data = nullptr;
    TNode *next = nullptr;
    TNode *prev = nullptr;
};