#pragma once
#include <string>
using namespace std;
// One song: just a bundle of data
class Song {
public:
    string title, artist, genre;
    int duration;     // seconds
    double rating;    // 0 to 5
    int playCount;    // used by Wrapped

    Song(string t = "", string a = "", string g = "", int d = 0, double r = 0)
        : title(t), artist(a), genre(g), duration(d), rating(r), playCount(0) {}
};
