#pragma once

#include "TLinkedList.hpp"
#include "TEdge.hpp"

/**
 * @file   TVertex.hpp
 * @brief  Dear student, this file contains the definition of the TVertex class
 * template, which represents a vertex in a graph data structure. The TVertex
 * class holds a name, a payload (which is typically a pointer to a specific
 * object), and a list of incident edges. Please ask for help in Discord if you
 * have any questions or need assistance with the implementation.
 */

// Add your template here:

template <typename T> struct TVertex {
    T *data = nullptr; // Payload.
    bool visited = false;
    TLinkedList<TEdge<T>> adjacencyList{true}; // Owns data.
};