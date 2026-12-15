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

static void printSongDetails(const TSong *song) {
    std::println("{} - {} ({}), Genre: {}, Source: {}", song->artist,
                 song->title, song->year, song->genre, song->source);
}

static void UpdateUI(TSong *nowPlaying) {
    std::println("Now playing: {}", nowPlaying->title);
}

static void PlayNextSong(TQueue<TSong> &standardQueue, TQueue<TSong> &wishQueue,
                         TStack<TSong> &playHistory, TSong *&nowPlaying) {
    if (nowPlaying) {
        playHistory.Push(nowPlaying);
        nowPlaying = nullptr;
    }

    if (!wishQueue.IsEmpty())
        nowPlaying = wishQueue.Dequeue();
    else if (!standardQueue.IsEmpty())
        nowPlaying = standardQueue.Dequeue();

    if (nowPlaying)
        UpdateUI(nowPlaying);
    else
        std::println("Both playback queues are empty.");
}

static void SkipSong(TStack<TSong> &playHistory, TSong *&nowPlaying) {
    if (!nowPlaying) {
        std::println("No song to skip.");
        return;
    }

    std::println("Skipped: {}", nowPlaying->title);
    playHistory.Push(nowPlaying);
    nowPlaying = nullptr;
}

// Intended behavior is to allow users to backtrack through the history.
// Therefore, current song is not pushed back onto the history stack.
static void PlayPreviousSong(TStack<TSong> &playHistory, TSong *&nowPlaying) {
    if (playHistory.IsEmpty()) {
        std::println("No previous song.");
        return;
    }

    // Previous navigation replaces the current track without adding it back.
    nowPlaying = playHistory.Pop();
    UpdateUI(nowPlaying);
}

static void ViewHistory(const TStack<TSong> &playHistory) {
    if (playHistory.IsEmpty()) {
        std::println("History is empty.");
        return;
    }

    std::println("Playback history (most recent first):");
    playHistory.Iterate([](const TSong *song) {
        std::println("{} - {}", song->artist, song->title);
    });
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

    Debug::LogInfo("Total songs read: {}", songs.GetSize());

    std::println("Library forward:");
    songs.Iterate(printSongDetails);

    std::println("Library backward:");
    songs.IterateBackward(printSongDetails);

    // This section doesn't aim to optimize search
    // Subsequent calls to GetAtIndex() are O(n), traversing the list linearly
    // each time. But the focus is demonstrating queue and stack usage.

    standardQueue.Enqueue(songs.GetAtIndex(0));
    Debug::LogInfo("Enqueued song: {} - {}", songs.GetAtIndex(0)->artist,
                   songs.GetAtIndex(0)->title);

    standardQueue.Enqueue(songs.GetAtIndex(1));
    Debug::LogInfo("Enqueued song: {} - {}", songs.GetAtIndex(1)->artist,
                   songs.GetAtIndex(1)->title);

    standardQueue.Enqueue(songs.GetAtIndex(2));
    Debug::LogInfo("Enqueued song: {} - {}", songs.GetAtIndex(2)->artist,
                   songs.GetAtIndex(2)->title);

    standardQueue.Enqueue(songs.GetAtIndex(3));
    Debug::LogInfo("Enqueued song: {} - {}", songs.GetAtIndex(3)->artist,
                   songs.GetAtIndex(3)->title);

    TSong *nowPlaying = nullptr;

    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);

    wishQueue.Enqueue(songs.GetAtIndex(30));
    Debug::LogInfo("Enqueued song (Wish Queue): {} - {}",
                   songs.GetAtIndex(30)->artist, songs.GetAtIndex(30)->title);

    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);
    SkipSong(playHistory, nowPlaying);
    PlayNextSong(standardQueue, wishQueue, playHistory, nowPlaying);

    ViewHistory(playHistory);
    PlayPreviousSong(playHistory, nowPlaying);

    return 0;
}