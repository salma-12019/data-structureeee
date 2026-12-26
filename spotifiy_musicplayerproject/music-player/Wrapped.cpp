#include "Wrapped.h"
#include "SearchingSorting.h"

vector<Song> topSongs(Playlist& list) {
    vector<Song> songs = list.toVector();
    sortSongs(songs, PLAY_COUNT, false);

    vector<Song> played;
    int size = songs.size();
    for (int i = 0; i < size; i++) {
        if (songs[i].playCount > 0) {
            played.push_back(songs[i]);
        }
    }
    return played;
}
