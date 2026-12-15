#include "app.h"

#include "DataStructures/TGraph.hpp"
#include "DataStructures/TLinkedList.hpp"
#include "DebugUtils/DebugUtils.hpp"
#include "StructureReader.h"
#include "prim.hpp"

#include <print>
#include <string>

#define UNREFERENCED_PARAMETER(x) (void)(x)

// Represents a graph node's name.
struct TArenaNode {
	std::string name;
};

int RunApp(int argc, char *argv[]) {
	UNREFERENCED_PARAMETER(argc);
	UNREFERENCED_PARAMETER(argv);

	Debug::TLogger logger;
	logger.SetLevel(Debug::ELevel::Information);

	TGraph<TArenaNode> graph(true);
	bool invalidEdge = false;
	int expectedNodes = -1;
	int expectedEdges = -1;
	int edgesRead = 0;

	ReadGraphFromFile(
		GraphEsportArenasFilePath,
		[&](const int aIndex, const int aTotalCount, const std::string &aNode) {
			UNREFERENCED_PARAMETER(aIndex);
			expectedNodes = aTotalCount;

			graph.AddVertex(new TArenaNode{aNode});
			return true;
		},
		[&](const int aIndex, const int aTotalCount, const std::string &aFromNode,
			const std::string &aToNode, float aWeight) {
			UNREFERENCED_PARAMETER(aIndex);
			expectedEdges = aTotalCount;

			auto *source = graph.FindVertex([&](const TArenaNode &node) {
				return node.name == aFromNode;
			});
			auto *destination = graph.FindVertex(
				[&](const TArenaNode &node) { return node.name == aToNode; });

			if (source == nullptr || destination == nullptr) {
				Debug::LogError(
					"Invalid edge '{} -> {}': one or both nodes were not found",
					aFromNode, aToNode);
				invalidEdge = true;
				return false;
			}

			graph.AddUndirectedEdge(source, destination, aWeight);
			++edgesRead;
			return true;
		});

	if (invalidEdge || expectedNodes <= 0 || graph.GetSize() != expectedNodes ||
		expectedEdges < 0 || edgesRead != expectedEdges) {
		Debug::LogError("Category 4 Option 1: Graph loading failed or record counts do not match");
		return 1;
	}

	auto *startVertex = graph.GetFirstVertex();
	if (startVertex == nullptr) {
		Debug::LogError("Category 4 Option 1: Graph was empty after parsing");
		return 1;
	}

	TLinkedList<TMstEdge<TArenaNode>> mstEdges(true);
	TPrimResult<TArenaNode> result = RunPrimMst(graph, startVertex, mstEdges);

	if (!result.isConnected) {
		Debug::LogError(
			"Graph is disconnected: the start component contains {}/{} vertices; no complete MST exists",
			result.visitedVertexCount, graph.GetSize());
		return 1;
	}

	std::println("MST edges:");
	mstEdges.Iterate([](TMstEdge<TArenaNode> *edge) {
		if (edge == nullptr || edge->source == nullptr || edge->destination == nullptr ||
			edge->source->data == nullptr || edge->destination->data == nullptr) {
			return;
		}

		std::println("- {} -> {} ({:.2f})", edge->source->data->name,
					 edge->destination->data->name, edge->weight);
	});

	std::println("Total MST cost: {:.2f}", result.totalCost);

	return 0;
}
