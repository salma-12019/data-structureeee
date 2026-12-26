#ifndef SONG_H
#define SONG_H

#include <string>
using namespace std;

class Song {
public:
    string title;
    string artist;
    string genre;
    int duration;
    double rating;
    int playCount;

    Song() {
        title = "";
        artist = "";
        genre = "";
        duration = 0;
        rating = 0;
        playCount = 0;
    }

    Song(string t, string a, string g, int d, double r) {
        title = t;
        artist = a;
        genre = g;
        duration = d;
        rating = r;
        playCount = 0;
    }
};

#endif
