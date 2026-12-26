#pragma once
#include <string>
#include <vector>
#include "song.h"
using namespace std;

// One box in the list: a song plus arrows to its neighbours
struct Node {
    Song song;
    Node* next = nullptr;
    Node* prev = nullptr;
    Node(const Song& s) : song(s) {}
};

// Doubly linked list of songs
class Playlist {
    Node* head = nullptr;     // first song
    Node* tail = nullptr;     // last song
    Node* current = nullptr;  // selected song

public:
    string name = "My Playlist";

    Playlist() = default;
    Playlist(const Playlist&) = delete;             // copying would free nodes twice
    Playlist& operator=(const Playlist&) = delete;

    ~Playlist() {                        // free the memory of every node
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void append(const Song& s) {         // add at the end, O(1)
        Node* node = new Node(s);
        if (head == nullptr) {
            head = tail = current = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    // Each of these returns the song now playing, or nullptr if it can't move
    Song* play() {
        if (current == nullptr) return nullptr;
        current->song.playCount++;
        return &current->song;
    }
    Song* next() {
        if (current == nullptr || current->next == nullptr) return nullptr;
        current = current->next;
        return play();
    }
    Song* previous() {
        if (current == nullptr || current->prev == nullptr) return nullptr;
        current = current->prev;
        return play();
    }

    vector<Song> toVector() const { // copy the list into an array, O(n)
        vector<Song> songs;
        for (Node* n = head; n != nullptr; n = n->next) songs.push_back(n->song);
        return songs;
    }
};
