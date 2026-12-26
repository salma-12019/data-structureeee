#pragma once
#include <string>

// One song: just a bundle of data
class Song {
public:
    std::string title, artist, genre;
    int duration;     // seconds
    double rating;    // 0 to 5
    int playCount;    // used by Wrapped

    Song(std::string t = "", std::string a = "", std::string g = "", int d = 0, double r = 0)
        : title(t), artist(a), genre(g), duration(d), rating(r), playCount(0) {}
};
