
#include "DataStructures/TLinkedList.hpp"
#include "StructureReader.h"
#include "qsort.hpp"
#include <print>
#include <random>
#include <string>

#define UNREFERENCED_PARAMETER(x) (void)(x)

enum class TPersonStatus {
    GUEST,
    EMPLOYEE,
};

struct TPerson {
    std::string firstName;
    std::string lastName;
    TPersonStatus status;
    int cabinSize;
};

// Sort by last name first, then by first name if last names are equal.
bool CompareAlphabetic(const TPerson &a, const TPerson &b) noexcept {
    if (a.lastName != b.lastName) {
        return a.lastName < b.lastName;
    }
    return a.firstName < b.firstName;
}

int RunApp(int argc, char *argv[]) {
    UNREFERENCED_PARAMETER(argc);
    UNREFERENCED_PARAMETER(argv);

    TLinkedList<TPerson> guests(true);
    TLinkedList<TPerson> employees(true);

    std::mt19937 generator{std::random_device{}()};
    std::uniform_int_distribution<int> dist(1, 4);

    ReadNamesFromFile([&](const int aIndex, const int aTotalCount,
                          const std::string &aFirstName,
                          const std::string &aLastName) {
        if (aIndex < 1500) {
            TPerson *guest = new TPerson{aFirstName, aLastName,
                                         TPersonStatus::GUEST, dist(generator)};
            guests.Append(guest);
        } else {
            TPerson *employee =
                new TPerson{aFirstName, aLastName, TPersonStatus::EMPLOYEE,
                            dist(generator)};
            employees.Append(employee);
        }
        return true;
    });

    employees.MergeSort(CompareAlphabetic);
    guests.MergeSort(CompareAlphabetic);


    TPerson **guestArray = new TPerson *[guests.GetSize()];
    
    int index = 0;
    // Collect all guests into the array.
    guests.Iterate([&](TPerson *person) { 
        guestArray[index++] = person; 
    });

    // TODO: Task 4 before Task 3.
    // ...

    // Sort the array of guests by cabin size, and then by last name if cabin
    // sizes are equal.
    QuickSort<TPerson>(guestArray, guests.GetSize(),
              [](const TPerson &a, const TPerson &b) noexcept {
                  if (a.cabinSize != b.cabinSize) {
                      return a.cabinSize < b.cabinSize;
                  }
                  return a.lastName < b.lastName;
              }
    );

    for (int i = 0; i < guests.GetSize(); ++i) {
        std::println("{} {} (Cabin Size: {})", guestArray[i]->lastName,
                     guestArray[i]->firstName, guestArray[i]->cabinSize);
    }

    delete guestArray;
    return 0;
}