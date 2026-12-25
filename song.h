#ifndef SONG_H
#define SONG_H
#include <string>
#include <iostream>
using namespace std;
/*to create song class 3ayz ytl3ly ehh??
1- yetala3ly name of song , artist , duration , no. of times played for wrapped??? maybe
2- defult constructor ???
bs kda
*/
class Song(){
    public:
    string title;
    string artist;
    float duration; //float is for in the future we make gui and need to convert from seconds to minutes not sure how yet?
    int count; // no times played

    Song(){ // defult constructor
        title = " ";
        artist = " ana ";
        duration = 0;
        count = 0;
    }
     Song(string t, string a, int duration) {//constructor with variables
        title = t;
        artist = a;
        duration = duration;
        count = 0;
    }
    void playcount(){
        count++;
    }
};


#endif
