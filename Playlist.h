/* for the header of the playlist a doubly linked list is what I will use in it
notes; we need to change the input data to call the Song class
playlist functions
1-append
2-show name of playlist
3-go back and front
4-search for song by name */

#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <iostream>
#include "song.h"
using namespace std;

class Node {
public:
    Song song;
    Node* next;
    Node* prev;

    Node(Song s) {
        song = s;
        next = nullptr;
        prev = nullptr;
    }
};

class playlist { // doubly linked list
private:
    string name;
    Node* head;
    Node* tail;
    Node* current; // to check the current song
    int counter; // gives each song a number in a function

public:
    playlist() {
        name = "blank";
        head = nullptr;
        tail = nullptr;
        current = nullptr;
        counter = 0; // initialized so it doesn't hold garbage
    }

    // 1- append add song to the end of playlist
    void append(Song s) {
        Node* newNode = new Node(s);
        counter++;
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            current = newNode; // fixed capitalization (newNode)
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // 2- show playlist name
    void setname(string pname) {
        name = pname;
    }

    void showname() {
        cout << "Your Playlist:" << name;
    }

    // 3- go back and go front
    void gofront() { // go to next song
        if (current == nullptr) {
            cout << "playlist is empty" << endl;
        } else if (current->next != nullptr) {
            current = current->next;
            current->song.playcount();
            cout << "playing:" << current->song.title << endl;
        } else {
            cout << "last song" << endl;
        }
    }

    void goBack() { // move to previous song
        if (current == nullptr) {
            cout << "empty" << endl;
        } else if (current->prev != nullptr) {
            current = current->prev;
            current->song.playcount(); // updates count for Wrapped
            cout << "playing: " << current->song.title << " - " << current->song.artist << endl;
        } else {
            cout << "first song" << endl;
        }
    }

    // 4-search by name
    Node* searchByName(string songName) {
        Node* temp = head;
        int pos = 1; // counter to show the song's number
        while (temp != nullptr) {
            if (temp->song.title == songName) {
                cout << "Found #" << pos << ": " << temp->song.title << " by " << temp->song.artist << endl;
                return temp;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Song not found." << endl;
        return nullptr;
    }
};

#endif
