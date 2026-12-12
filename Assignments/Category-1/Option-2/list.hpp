
template<typename T>
struct TNode {
    T* data = nullptr;
};

template<typename T>
class TLinkedList {
    using TNode = TNode<T>;
  public:
    TLinkedList() {
        mHead = new TNode();
    }
    void Append(T data) {
        TNode *currentNode = mHead;
        while (true) {
            if (currentNode->next == nullptr) {
                currentNode->next = new TNode(data);
                currentNode->prev = currentNode;
                return;
            }
            currentNode = currentNode->next;
        }
    }
    void Prepend(T data) {
        TNode *node = new TNode(data);
        node->next = mHead->next;
        mHead->next = node;
    }

    TNode *GetAtIndex(unsigned int index) {
        TNode *currentNode = mHead;
        for (unsigned int i = 0; i < index + 1; i++) {
            if (currentNode->next == nullptr)
                return nullptr;
            currentNode = currentNode->next;
        }
        return currentNode;
    }
    void Remove(unsigned int index) {
        TNode *previousNode{}, *currentNode = mHead;
        for (unsigned int i = 0; i < index + 1; i++) {
            if (currentNode->next != nullptr) {
                previousNode = currentNode;
                currentNode = currentNode->next;
            }
        }
        if (previousNode != nullptr && currentNode != nullptr) {
            previousNode->next = currentNode->next;
            currentNode->next->prev = previousNode;
            delete currentNode;
        }
    }
    void Reverse() {
        TNode *previousNode{nullptr}, *nextNode{nullptr};

        for (TNode *currentNode = mHead->next; currentNode != nullptr;
             currentNode = nextNode) {
            nextNode = currentNode->next;
            currentNode->next = previousNode;
            currentNode->prev = nextNode;
            previousNode = currentNode;
        }
        mHead->next = previousNode;
    }

    T *SearchFor(FCheckMovie func, void *criteria) {
        for (TNode *currentNode = mHead->next; currentNode != nullptr;
             currentNode = currentNode->next) {
            if (func(&currentNode->data, criteria)) {
                return &currentNode->data;
            }
        }
        return nullptr;
    }

  private:
    TNode *mHead;
};