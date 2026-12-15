#pragma once

#include "DataStructures/TEdge.hpp"
#include "DataStructures/TGraph.hpp"
#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TVertex.hpp"
#include "minheap.hpp"

template <typename T> struct TMstEdge {
    TVertex<T> *source = nullptr;
    TVertex<T> *destination = nullptr;
    float weight = 0.0f;
};

template <typename T> struct TPrimResult {
    float totalCost = 0.0f;
    int visitedVertexCount = 0;
    bool isConnected = false;
};

template <typename T> struct THeapItem {
    TVertex<T> *source = nullptr;
    TVertex<T> *destination = nullptr;
    float weight = 0.0f;
};

template <typename T>
bool CompareHeapItemsByWeight(const THeapItem<T> &left,
                              const THeapItem<T> &right) noexcept {
    return left.weight < right.weight;
}

template <typename T>
TPrimResult<T> RunPrimMst(TGraph<T> &graph, TVertex<T> *startVertex,
                          TLinkedList<TMstEdge<T>> &mstEdges) {
    using Vertex = TVertex<T>;
    using Edge = TEdge<T>;
    using MstEdge = TMstEdge<T>;

    TPrimResult<T> result{};
    mstEdges.Clear();
    graph.ResetVisitedFlags();

    if (startVertex == nullptr || graph.IsEmpty()) {
        return result;
    }

    TMinHeap<THeapItem<T>> candidateEdges(CompareHeapItemsByWeight, true);

    startVertex->visited = true;
    result.visitedVertexCount = 1;

    graph.IterateAdjacentEdges(startVertex, [&](Edge *edge) {
        if (edge != nullptr && edge->destination != nullptr) {
            candidateEdges.Push(new THeapItem<T>{
                edge->source, edge->destination, edge->weight});
        }
    });

    while (!candidateEdges.IsEmpty() &&
           mstEdges.GetSize() < graph.GetSize() - 1) {
        THeapItem<T> *candidate = candidateEdges.PopMin();
        if (candidate == nullptr || candidate->destination == nullptr) {
            delete candidate;
            continue;
        }

        if (candidate->destination->visited) {
            delete candidate;
            continue;
        }

        candidate->destination->visited = true;
        ++result.visitedVertexCount;

        mstEdges.Append(new MstEdge{
            candidate->source, candidate->destination, candidate->weight});
        result.totalCost += candidate->weight;

        Vertex *expandedVertex = candidate->destination;
        delete candidate;

        graph.IterateAdjacentEdges(expandedVertex, [&](Edge *edge) {
            if (edge != nullptr && edge->destination != nullptr &&
                !edge->destination->visited) {
                candidateEdges.Push(new THeapItem<T>{
                    edge->source, edge->destination, edge->weight});
            }
        });
    }

    result.isConnected = (result.visitedVertexCount == graph.GetSize());
    return result;
}
