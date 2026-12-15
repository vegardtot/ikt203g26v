#pragma once

#include "TCollection.hpp"
#include "TEdge.hpp"
#include "TLinkedList.hpp"
#include "TVertex.hpp"

#include <functional>
#include <stdexcept>

/**
 * @file   TGraph.hpp
 * @brief  Dear student, this file contains the definition of the TGraph class
 * template, which represents a graph data structure. The TGraph class holds a
 * collection of vertices and edges, and provides methods for inserting and
 * retrieving them. Please ask for help in Discord if you have any questions or
 * need assistance with the implementation.
 */

template <typename T> class TGraph final : public TCollection {

    using Vertex = TVertex<T>;
    using Edge = TEdge<T>;

  public:
    using FVertexFilter = bool (*)(const T &);

    TGraph(bool isOwner = true) : m_isOwner(isOwner), m_vertices(true) {}

    ~TGraph() { Clear(); }

    Vertex *AddVertex(T *data) {
        if (data == nullptr) {
            throw std::invalid_argument("Cannot add a null vertex to graph");
        }

        Vertex *vertex = new Vertex{data};
        m_vertices.Append(vertex);
        return vertex;
    }

    Edge *AddDirectedEdge(Vertex *source, Vertex *destination, float weight) {
        if (source == nullptr || destination == nullptr) {
            throw std::invalid_argument(
                "Cannot add edge with null source or destination vertex");
        }

        Edge *edge = new Edge{source, destination, weight};
        source->adjacencyList.Append(edge);
        return edge;
    }

    void AddUndirectedEdge(Vertex *left, Vertex *right, float weight) {
        AddDirectedEdge(left, right, weight);
        AddDirectedEdge(right, left, weight);
    }

    Vertex *FindVertex(FVertexFilter predicate) const {
        if (predicate == nullptr) {
            throw std::invalid_argument("Vertex predicate cannot be null");
        }

        Vertex *found = nullptr;
        m_vertices.Iterate([&](Vertex *vertex) {
            if (found == nullptr && vertex != nullptr &&
                vertex->data != nullptr && predicate(*vertex->data)) {
                found = vertex;
            }
        });
        return found;
    }
    
    // Template overload for capturing lambdas.
    template <typename Predicate>
    Vertex *FindVertex(Predicate predicate) const {
        Vertex *found = nullptr;
        m_vertices.Iterate([&](Vertex *vertex) {
            if (found == nullptr && vertex != nullptr &&
                vertex->data != nullptr && predicate(*vertex->data)) {
                found = vertex;
            }
        });
        return found;
    }

    template <typename Action>
    void IterateAdjacentEdges(const Vertex *vertex, Action action) const {
        if (vertex == nullptr) {
            throw std::invalid_argument(
                "Cannot iterate edges for a null vertex");
        }

        vertex->adjacencyList.Iterate([&](Edge *edge) { action(edge); });
    }

    void ResetVisitedFlags() {
        m_vertices.Iterate([](Vertex *vertex) {
            if (vertex != nullptr) {
                vertex->visited = false;
            }
        });
    }

    Vertex *GetFirstVertex() const {
        return IsEmpty() ? nullptr : m_vertices.GetAtIndex(0);
    }

    int GetSize() const override { return m_vertices.GetSize(); }

    bool IsEmpty() const override { return m_vertices.IsEmpty(); }

    void Clear() override {
        while (!m_vertices.IsEmpty()) {
            Vertex *vertex = m_vertices.RemoveAtIndex(0);
            if (vertex == nullptr) {
                continue;
            }

            if (m_isOwner) {
                delete vertex->data;
                vertex->data = nullptr;
            }

            delete vertex;
        }
    }

  private:
    bool m_isOwner = true;
    TLinkedList<Vertex> m_vertices;
};
