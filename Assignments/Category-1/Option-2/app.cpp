// Option 2 part of Assignments/Category-1

#include "DataStructures/TLinkedList.hpp"
#include "DataStructures/TQueue.hpp"
#include "DataStructures/TStack.hpp"
#include "DebugUtils/DebugUtils.hpp"
#include "StructureReader.h"
#include <print>
#include <string>

// Helper for warnings treated as errors
// Warning unreferenced parameter
#define UNREFERENCED_PARAMETER(x) (void)(x)

struct TSong {
    std::string artist;
    std::string title;
    std::string year;
    std::string genre;
    std::string source;
};

static void UpdateUI(TSong *nowPlaying) { 
    std::println("Now playing: {}", nowPlaying->title);
}

static void PlayNextSong(TQueue<TSong> &standardQueue, TQueue<TSong> &wishQueue, TStack<TSong> &playHistory, TSong *nowPlaying) {
    nowPlaying =
        !wishQueue.IsEmpty() ? wishQueue.Dequeue() : standardQueue.Dequeue();
    playHistory.Push(nowPlaying);
    UpdateUI(nowPlaying);
}

static void SkipSong(TStack<TSong> &playHistory, TSong *nowPlaying) {
    if (!playHistory.IsEmpty()) {
        TSong *skippedSong = playHistory.Peek();
        std::println("Skipped: {}", skippedSong->title);
    }
    nowPlaying = nullptr;
}

static void ReplaySong(TStack<TSong> &playHistory, TSong *nowPlaying) {
    if (!playHistory.IsEmpty()) {
        nowPlaying = playHistory.Peek();
        std::println("Replaying: {}", nowPlaying->title);
        UpdateUI(nowPlaying);
    } else {
        std::println("No song to replay.");
    }
}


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
    
    TQueue<TSong> standardQueue{};
    TQueue<TSong> wishQueue{};
    TStack<TSong> playHistory{};

    standardQueue.Enqueue(songs.GetAtIndex(0));
    standardQueue.Enqueue(songs.GetAtIndex(1));
    standardQueue.Enqueue(songs.GetAtIndex(2));
    standardQueue.Enqueue(songs.GetAtIndex(3));

    TSong *nowPlaying = nullptr;

    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);

    wishQueue.Enqueue(songs.GetAtIndex(30));
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);
    SkipSong(playHistory, nowPlaying);
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);

    ReplaySong(playHistory, nowPlaying);

    return 0;
}