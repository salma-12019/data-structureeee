#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <vector>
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

class Playlist {
private:
    Node* head;
    Node* tail;
    Node* current;

public:
    string name;

    Playlist() {
        name = "My Playlist";
        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }

    ~Playlist() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void append(Song s) {
        Node* newNode = new Node(s);

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            current = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    Song* play() {
        if (current == nullptr) {
            return nullptr;
        }
        current->song.playCount++;
        return &current->song;
    }

    Song* next() {
        if (current == nullptr) {
            return nullptr;
        }
        if (current->next == nullptr) {
            return nullptr;
        }
        current = current->next;
        return play();
    }

    Song* previous() {
        if (current == nullptr) {
            return nullptr;
        }
        if (current->prev == nullptr) {
            return nullptr;
        }
        current = current->prev;
        return play();
    }

    vector<Song> toVector() {
        vector<Song> songs;
        Node* temp = head;
        while (temp != nullptr) {
            songs.push_back(temp->song);
            temp = temp->next;
        }
        return songs;
    }
};

#endif
