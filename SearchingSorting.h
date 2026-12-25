#pragma once
#include <vector>
#include <string>
#include "Song.h"

// Options for which song attribute to sort by
enum class SortBy {
    TITLE,
    ARTIST,
    GENRE,
    PLAY_COUNT,
    RATING
};

// Sorts the song list in-place (ascending = true for A-Z / low-high, false for Z-A / high-low)
void sortSongs(std::vector<Song>& songs, SortBy criteria, bool ascending = true);

// Fast O(log n) exact title lookup; returns the index or -1 if not found (requires list sorted by TITLE ascending)
int binarySearchByTitle(const std::vector<Song>& sortedSongs, const std::string& targetTitle);

// Returns all songs whose title contains the search keyword (case-insensitive)
std::vector<Song> searchByTitle(const std::vector<Song>& songs, const std::string& keyword);

// Returns all songs whose artist name contains the search keyword (case-insensitive)
std::vector<Song> searchByArtist(const std::vector<Song>& songs, const std::string& keyword);

// Returns all songs matching the given genre keyword (case-insensitive)
std::vector<Song> searchByGenre(const std::vector<Song>& songs, const std::string& keyword);

// Returns all songs with a rating greater than or equal to minRating
std::vector<Song> searchByMinRating(const std::vector<Song>& songs, double minRating);
