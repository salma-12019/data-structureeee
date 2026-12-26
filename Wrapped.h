#pragma once
#include <vector>
#include "Playlist.h"
using namespace std;

// Songs that were played at least once, most played first
vector<Song> topSongs(const Playlist& list);
