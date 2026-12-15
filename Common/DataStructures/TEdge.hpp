#pragma once

/**
 * @file   TEdge.hpp
 * @brief  Dear student, this file contains the definition of the TEdge class
 * template, which represents an edge in a graph data structure. The TEdge class
 * holds a source vertex, a destination vertex, and a weight for the edge.
 * 				Please ask for help in Discord if you have any questions or need
 * assistance with the implementation.
 */

// Add your template here:

// Forward declaration of TVertex to avoid circular dependency
template <typename T> struct TVertex;

template <typename T> struct TEdge {
    TVertex<T> *source = nullptr;
    TVertex<T> *destination = nullptr;
    float weight = 0.0f;
};