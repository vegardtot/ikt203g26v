// Option 2 part of Assignments/Category-1

#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DebugUtils/DebugUtils.hpp"
#include "StructureReader.h"
#include <print>
#include <string>

// using FSongRead =
// std::function<bool(
//      const int aIndex,
//      const int aTotalCount,
//      const std::string& aArtist,
//      const std::string& aTitle,
//      const std::string& aYear,
//      const std::string& aGenre,
//      const std::string& aSource
// )>;

struct TSong {
    std::string artist;
    std::string title;
    std::string year;
    std::string genre;
    std::string source;
};

#define UNREFERENCED_PARAMETER(x) (void)(x)

int RunApp(int argc, char *argv[]) {
    UNREFERENCED_PARAMETER(argc);
    UNREFERENCED_PARAMETER(argv);

    Debug::TLogger logger;
    logger.SetLevel(Debug::ELevel::Verbose);

    TLinkedList<TSong> songs(true);
    ReadSongsFromFile(
        [&songs](const int aIndex, const int aTotalCount,
                 const std::string &aArtist, const std::string &aTitle,
                 const std::string &aYear, const std::string &aGenre,
                 const std::string &aSource) {
            UNREFERENCED_PARAMETER(aIndex);
            UNREFERENCED_PARAMETER(aTotalCount);
            songs.Append(new TSong{aArtist, aTitle, aYear, aGenre, aSource});
            return true; // Continue reading
        });


    songs.Iterate([](TSong* song) {
        std::println("Song: {} - {} ({}) [{}] from {}", song->artist, song->title, song->year, song->genre, song->source);
    });    
    
    TQueue<TSong> songQueue{};
    songQueue.Enqueue(songs.GetAtIndex(0));

    return 0;
}