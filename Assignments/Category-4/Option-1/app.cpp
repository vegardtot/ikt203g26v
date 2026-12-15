#include "app.h"

#include "DataStructures/TGraph.hpp"
#include "DataStructures/TLinkedList.hpp"
#include "DebugUtils/DebugUtils.hpp"
#include "StructureReader.h"
#include "prim.hpp"

#include <print>
#include <string>

#define UNREFERENCED_PARAMETER(x) (void)(x)

struct TArenaNode {
	std::string name;
};

int RunApp(int argc, char *argv[]) {
	UNREFERENCED_PARAMETER(argc);
	UNREFERENCED_PARAMETER(argv);

	Debug::TLogger logger;
	logger.SetLevel(Debug::ELevel::Information);

	TGraph<TArenaNode> graph(true);

	ReadGraphFromFile(
		GraphEsportArenasFilePath,
		[&](const int aIndex, const int aTotalCount, const std::string &aNode) {
			UNREFERENCED_PARAMETER(aIndex);
			UNREFERENCED_PARAMETER(aTotalCount);

			graph.AddVertex(new TArenaNode{aNode});
			return true;
		},
		[&](const int aIndex, const int aTotalCount, const std::string &aFromNode,
			const std::string &aToNode, float aWeight) {
			UNREFERENCED_PARAMETER(aIndex);
			UNREFERENCED_PARAMETER(aTotalCount);

			auto *source = graph.FindVertex([&](const TArenaNode &node) {
				return node.name == aFromNode;
			});
			auto *destination = graph.FindVertex(
				[&](const TArenaNode &node) { return node.name == aToNode; });

			if (source == nullptr || destination == nullptr) {
				Debug::LogWarning(
					"Skipping edge '{} -> {}' because one or both nodes were not found",
					aFromNode, aToNode);
				return true;
			}

			graph.AddUndirectedEdge(source, destination, aWeight);
			return true;
		});

	auto *startVertex = graph.GetFirstVertex();
	if (startVertex == nullptr) {
		Debug::LogError("Category 4 Option 1: Graph was empty after parsing");
		return 1;
	}

	TLinkedList<TMstEdge<TArenaNode>> mstEdges(true);
	TPrimResult<TArenaNode> result = RunPrimMst(graph, startVertex, mstEdges);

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

	if (!result.isConnected) {
		Debug::LogWarning(
			"Graph appears disconnected. Built a partial spanning forest (visited {}/{} vertices)",
			result.visitedVertexCount, graph.GetSize());
	}

	return 0;
}
