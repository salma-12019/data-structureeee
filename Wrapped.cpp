#include "Wrapped.h"
#include "SearchingSorting.h"
using namespace std;

vector<Song> topSongs(const Playlist& list) {
    vector<Song> songs = list.toVector();
    sortSongs(songs, SortBy::PLAY_COUNT, false);   // false = high to low
    while (!songs.empty() && songs.back().playCount == 0) songs.pop_back();
    return songs;
}
