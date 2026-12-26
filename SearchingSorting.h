#pragma once
#include <vector>
#include <string>
#include "song.h"
using namespace std;

// Options for which song attribute to sort by
enum class SortBy {
    TITLE,
    ARTIST,
    GENRE,
    PLAY_COUNT,
    RATING
};

// Sorts the song list in-place (ascending = true for A-Z / low-high, false for Z-A / high-low)
void sortSongs(vector<Song>& songs, SortBy criteria, bool ascending = true);

// Fast O(log n) exact title lookup; returns the index or -1 if not found (requires list sorted by TITLE ascending)
int binarySearchByTitle(const vector<Song>& sortedSongs, const string& targetTitle);

// Returns all songs whose title contains the search keyword (case-insensitive)
vector<Song> searchByTitle(const vector<Song>& songs, const string& keyword);

// Returns all songs whose artist name contains the search keyword (case-insensitive)
vector<Song> searchByArtist(const vector<Song>& songs, const string& keyword);

// Returns all songs matching the given genre keyword (case-insensitive)
vector<Song> searchByGenre(const vector<Song>& songs, const string& keyword);

// Returns all songs with a rating greater than or equal to minRating
vector<Song> searchByMinRating(const vector<Song>& songs, double minRating);
