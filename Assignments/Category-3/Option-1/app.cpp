#include "app.h"
#include "tree.hpp"

#include "MiscUtils/CalculateHash.h"
#include "StructureReader.h"
#include <print>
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

    BinarySearchTree<TEmployee> bst(true); // Holds ownership.
    AVLTree<TEmployee> avl(false);         // No ownership.

    ReadNamesFromFile([&](const int aIndex, const int aTotalCount,
                          const std::string &aFirstName,
                          const std::string &aLastName) {
        UNREFERENCED_PARAMETER(aTotalCount);

        if (aIndex >= 200)
            return false; // Stop reading after 200 names.

        TEmployee *employee = new TEmployee{
            aFirstName, aLastName,
            CalculateHash(aFirstName + aLastName + std::to_string(aIndex))};
        bst.Insert(employee->id, employee);
        avl.Insert(employee->id, employee);
        
        std::println("Employee: {} {}, ID: {}", employee->firstName,
                     employee->lastName, employee->id);
        return true;
    });

   std::println("BST Tree Height: {}", bst.GetTreeHeight());
   std::println("AVL Tree Height: {}", avl.GetTreeHeight());
   
   return 0;
}