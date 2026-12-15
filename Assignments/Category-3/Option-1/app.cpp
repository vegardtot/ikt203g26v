#include "app.h"
#include "tree.hpp"

#include "DataStructures/TLinkedList.hpp"
#include "StructureReader.h"
#include <new>
#include <print>
#include <random>
#include <stdexcept>
#include <string>

#define UNREFERENCED_PARAMETER(x) (void)(x)

struct TEmployee {
    std::string firstName;
    std::string lastName;
    unsigned int id;

    // Operator overload to compare employees based on their unique ID
    bool operator<(unsigned int otherId) const noexcept { return id < otherId; }

    // Friend function to allow otherId < employee
    friend bool operator<(const unsigned int otherId,
                          const TEmployee &employee) noexcept {
        return otherId < employee.id;
    }
};

int RunApp(int argc, char *argv[]) {

    UNREFERENCED_PARAMETER(argc);
    UNREFERENCED_PARAMETER(argv);

    TLinkedList<TEmployee> employees(true); // List to own the data.
    BinarySearchTree<TEmployee> bst(false);
    AVLTree<TEmployee> avl(false);

    std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<unsigned int> dist;

    ReadNamesFromFile([&](const int aIndex, const int aTotalCount,
                          const std::string &aFirstName,
                          const std::string &aLastName) {
        UNREFERENCED_PARAMETER(aTotalCount);

        if (aIndex >= 200)
            return false; // Stop reading after 200 names.

        const unsigned int id = dist(gen); // Random (0, max(unsigned int))

        TEmployee *employee = new TEmployee{aFirstName, aLastName, id};
        employees.Append(employee);

        // For the purpose of this assignment, we assume key collisions are
        // unlikely. Throw an unhandled exception if a collision occurs to
        // terminate the application.
        if (!bst.Insert(id, employee))
            throw std::runtime_error("BST rejected employee ID: " +
                                     std::to_string(id));

        if (!avl.Insert(id, employee))
            throw std::runtime_error("AVL rejected employee ID: " +
                                     std::to_string(id));

        return true; // Continue reading
    });

    std::println("BST Tree Height: {}", bst.GetTreeHeight());
    std::println("AVL Tree Height: {}", avl.GetTreeHeight());

    auto *someEmployee =
        employees.GetAtIndex(dist(gen) % 200); // Arbitrary index for demonstration.
    std::println("(AVL) Searching for employee: {} {}, ID: {}. STATUS: {}",
                 someEmployee->firstName, someEmployee->lastName,
                 someEmployee->id,
                 avl.Search(someEmployee->id) ? "Found" : "Not Found");

    // Demonstrate deletion of an employee from AVL tree.
    std::println("(AVL) Deleting employee: {} {}, ID: {}", someEmployee->firstName, someEmployee->lastName, someEmployee->id);
    avl.Delete(someEmployee->id);

    std::println(
        "(AVL) Searching for employee ID: {} after deletion. STATUS: {}",
        someEmployee->id, avl.Search(someEmployee->id) ? "Found" : "Not Found");

    return 0;
}