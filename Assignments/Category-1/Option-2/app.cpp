// Option 2 part of Assignments/Category-1

#include <print>
#include "DataStructures/TLinkedList.hpp"
#include "DebugUtils/DebugUtils.hpp"


int RunApp(int argc, char *argv[]) { 
    (argc);
    (argv); // Unused parameters

    Debug::TLogger logger;
    logger.SetLevel(Debug::ELevel::Error);

    TLinkedList<int> list1(true);
    list1.Append(new int(25));
    list1.Append(new int(50));
    list1.Prepend(new int(10));
    list1.Iterate([](int *data) { std::println("Data: {}", *data); });

    if (auto found = list1.Search(
        [](int *data, void *context) {
            int target = *static_cast<int *>(context);
            return *data == target;
        },
        new int(50)); found != nullptr) {
        std::println("Found at: {}", static_cast<const void *>(found));
    }

    Debug::LogInfo("This is an info message."); 
    std::println("Hello, World!");

    return 0;
}