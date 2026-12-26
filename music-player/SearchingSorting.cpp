#include "SearchingSorting.h"

string toLower(string text) {
    int length = text.size();
    for (int i = 0; i < length; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = text[i] + 32;
        }
    }
    return text;
}

bool contains(string text, string keyword) {
    return toLower(text).find(toLower(keyword)) != string::npos;
}

bool isSmaller(const Song& a, const Song& b, SortBy criteria) {
    if (criteria == TITLE) {
        return toLower(a.title) < toLower(b.title);
    } else if (criteria == ARTIST) {
        return toLower(a.artist) < toLower(b.artist);
    } else if (criteria == GENRE) {
        return toLower(a.genre) < toLower(b.genre);
    } else if (criteria == PLAY_COUNT) {
        return a.playCount < b.playCount;
    } else {
        return a.rating < b.rating;
    }
}

void mergeHalves(vector<Song>& songs, int left, int mid, int right, SortBy criteria, bool ascending) {
    vector<Song> temp;
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        bool takeRight;
        if (ascending) {
            takeRight = isSmaller(songs[j], songs[i], criteria);
        } else {
            takeRight = isSmaller(songs[i], songs[j], criteria);
        }

        if (takeRight) {
            temp.push_back(songs[j]);
            j++;
        } else {
            temp.push_back(songs[i]);
            i++;
        }
    }

    while (i <= mid) {
        temp.push_back(songs[i]);
        i++;
    }
    while (j <= right) {
        temp.push_back(songs[j]);
        j++;
    }

    int size = temp.size();
    for (int k = 0; k < size; k++) {
        songs[left + k] = temp[k];
    }
}

void mergeSortHelper(vector<Song>& songs, int left, int right, SortBy criteria, bool ascending) {
    if (left >= right) {
        return;
    }

    int mid = (left + right) / 2;
    mergeSortHelper(songs, left, mid, criteria, ascending);
    mergeSortHelper(songs, mid + 1, right, criteria, ascending);
    mergeHalves(songs, left, mid, right, criteria, ascending);
}

void sortSongs(vector<Song>& songs, SortBy criteria, bool ascending) {
    int size = songs.size();
    mergeSortHelper(songs, 0, size - 1, criteria, ascending);
}

int binarySearchByTitle(const vector<Song>& sortedSongs, string targetTitle) {
    string target = toLower(targetTitle);
    int left = 0;
    int right = sortedSongs.size();
    right = right - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        string midTitle = toLower(sortedSongs[mid].title);

        if (midTitle == target) {
            return mid;
        } else if (midTitle < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

vector<Song> searchByTitle(const vector<Song>& songs, string keyword) {
    vector<Song> results;
    int size = songs.size();
    for (int i = 0; i < size; i++) {
        if (contains(songs[i].title, keyword)) {
            results.push_back(songs[i]);
        }
    }
    return results;
}

vector<Song> searchByArtist(const vector<Song>& songs, string keyword) {
    vector<Song> results;
    int size = songs.size();
    for (int i = 0; i < size; i++) {
        if (contains(songs[i].artist, keyword)) {
            results.push_back(songs[i]);
        }
    }
    return results;
}

vector<Song> searchByGenre(const vector<Song>& songs, string keyword) {
    vector<Song> results;
    int size = songs.size();
    for (int i = 0; i < size; i++) {
        if (contains(songs[i].genre, keyword)) {
            results.push_back(songs[i]);
        }
    }
    return results;
}

vector<Song> searchByMinRating(const vector<Song>& songs, double minRating) {
    vector<Song> results;
    int size = songs.size();
    for (int i = 0; i < size; i++) {
        if (songs[i].rating >= minRating) {
            results.push_back(songs[i]);
        }
    }
    return results;
}
