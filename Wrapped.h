#pragma once
#include <vector>
#include "Playlist.h"

// Songs that were played at least once, most played first
std::vector<Song> topSongs(const Playlist& list);
