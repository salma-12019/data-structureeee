#include "SearchingSorting.h"
#include <cctype>

using namespace std;

// Converts text to lowercase so searches and sorting ignore capitalization
static string toLower(const string& text) {
    string result = text;
    for (char& c : result) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

// Checks whether song 'a' should come strictly before song 'b' for the chosen field and order
static bool comesBefore(const Song& a, const Song& b, SortBy criteria, bool ascending) {
    if (!ascending) return comesBefore(b, a, criteria, true);

    switch (criteria) {
        case SortBy::TITLE:      return toLower(a.title) < toLower(b.title);
        case SortBy::ARTIST:     return toLower(a.artist) < toLower(b.artist);
        case SortBy::GENRE:      return toLower(a.genre) < toLower(b.genre);
        case SortBy::PLAY_COUNT: return a.playCount < b.playCount;
        case SortBy::RATING:     return a.rating < b.rating;
    }
    return false;
}

// Merges two sorted halves of the vector back into a single sorted section
static void mergeHalves(vector<Song>& songs, int left, int mid, int right, SortBy criteria, bool ascending) {
    vector<Song> temp;
    temp.reserve(right - left + 1);

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (!comesBefore(songs[j], songs[i], criteria, ascending)) {
            temp.push_back(songs[i++]);
        } else {
            temp.push_back(songs[j++]);
        }
    }

    while (i <= mid)   temp.push_back(songs[i++]);
    while (j <= right) temp.push_back(songs[j++]);

    for (size_t k = 0; k < temp.size(); ++k) {
        songs[left + k] = temp[k];
    }
}

// Recursively splits the song list in half until single elements remain, then merges them in order
static void mergeSortHelper(vector<Song>& songs, int left, int right, SortBy criteria, bool ascending) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSortHelper(songs, left, mid, criteria, ascending);
    mergeSortHelper(songs, mid + 1, right, criteria, ascending);
    mergeHalves(songs, left, mid, right, criteria, ascending);
}

// Main sorting function: sorts the song list in-place
void sortSongs(vector<Song>& songs, SortBy criteria, bool ascending) {
    if (songs.size() <= 1) return;
    mergeSortHelper(songs, 0, static_cast<int>(songs.size()) - 1, criteria, ascending);
}

// Fast O(log n) exact title lookup; returns the index or -1 if not found (requires list sorted by TITLE ascending)
int binarySearchByTitle(const vector<Song>& sortedSongs, const string& targetTitle) {
    string target = toLower(targetTitle);
    int left = 0;
    int right = static_cast<int>(sortedSongs.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        string midTitle = toLower(sortedSongs[mid].title);

        if (midTitle == target) return mid;
        if (midTitle < target)  left = mid + 1;
        else                    right = mid - 1;
    }
    return -1;
}

// Returns all songs whose title contains the search keyword (case-insensitive)
vector<Song> searchByTitle(const vector<Song>& songs, const string& keyword) {
    vector<Song> results;
    string key = toLower(keyword);

    for (const Song& s : songs) {
        if (toLower(s.title).find(key) != string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

// Returns all songs whose artist name contains the search keyword (case-insensitive)
vector<Song> searchByArtist(const vector<Song>& songs, const string& keyword) {
    vector<Song> results;
    string key = toLower(keyword);

    for (const Song& s : songs) {
        if (toLower(s.artist).find(key) != string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

// Returns all songs matching the given genre keyword (case-insensitive)
vector<Song> searchByGenre(const vector<Song>& songs, const string& keyword) {
    vector<Song> results;
    string key = toLower(keyword);

    for (const Song& s : songs) {
        if (toLower(s.genre).find(key) != string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

// Returns all songs with a rating greater than or equal to minRating
vector<Song> searchByMinRating(const vector<Song>& songs, double minRating) {
    vector<Song> results;
    for (const Song& s : songs) {
        if (s.rating >= minRating) {
            results.push_back(s);
        }
    }
    return results;
}
