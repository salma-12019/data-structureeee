#ifndef SEARCHINGSORTING_H
#define SEARCHINGSORTING_H

#include <string>
#include <vector>
#include "song.h"
using namespace std;

enum SortBy { TITLE, ARTIST, GENRE, PLAY_COUNT, RATING };

void sortSongs(vector<Song>& songs, SortBy criteria, bool ascending = true);

int binarySearchByTitle(const vector<Song>& sortedSongs, string targetTitle);

vector<Song> searchByTitle(const vector<Song>& songs, string keyword);
vector<Song> searchByArtist(const vector<Song>& songs, string keyword);
vector<Song> searchByGenre(const vector<Song>& songs, string keyword);

vector<Song> searchByMinRating(const vector<Song>& songs, double minRating);

#endif
