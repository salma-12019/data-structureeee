#include <windows.h>
#include <cstdlib>
#include <string>
#include <vector>
#include "Integration.h"
#include "Playlist.h"
#include "SearchingSorting.h"
#include "Wrapped.h"
using namespace std;

Playlist playlist;

HWND output;
HWND status;
HWND searchBox;
HWND titleBox;
HWND artistBox;
HWND genreBox;
HWND secondsBox;
HWND ratingBox;
HFONT symbolFont;

const int ADD = 1;
const int PREV = 2;
const int PLAY = 3;
const int NEXT = 4;
const int FIND = 5;
const int SORT = 6;
const int WRAPPED = 7;
const int SHOW = 8;

string textOf(HWND box) {
    char buffer[200];
    GetWindowTextA(box, buffer, 200);
    return buffer;
}

void say(string message) {
    SetWindowTextA(status, message.c_str());
}

void show(vector<Song> songs) {
    SendMessageA(output, LB_RESETCONTENT, 0, 0);

    int size = songs.size();
    for (int i = 0; i < size; i++) {
        Song s = songs[i];
        string rating = to_string(s.rating).substr(0, 3);

        string line = s.title + " - " + s.artist;
        line = line + " | " + s.genre;
        line = line + " | " + rating;
        line = line + " | x" + to_string(s.playCount);

        SendMessageA(output, LB_ADDSTRING, 0, (LPARAM)line.c_str());
    }

    say(to_string(size) + " song(s)");
}

void showPlaying(Song* song, string errorMessage) {
    if (song == nullptr) {
        say(errorMessage);
        return;
    }
    show(playlist.toVector());
    say("Playing: " + song->title + " - " + song->artist);
}

void addSong() {
    string title = textOf(titleBox);
    string artist = textOf(artistBox);
    string genre = textOf(genreBox);
    int seconds = atoi(textOf(secondsBox).c_str());
    double rating = atof(textOf(ratingBox).c_str());

    if (title == "" || seconds < 0 || rating < 0 || rating > 5) {
        say("Invalid song");
        return;
    }

    Song newSong(title, artist, genre, seconds, rating);
    playlist.append(newSong);
    show(playlist.toVector());
}

void click(int button) {
    vector<Song> songs = playlist.toVector();

    if (button == ADD) {
        addSong();
    } else if (button == PREV) {
        showPlaying(playlist.previous(), "Already at the first song");
    } else if (button == PLAY) {
        showPlaying(playlist.play(), "Playlist is empty");
    } else if (button == NEXT) {
        showPlaying(playlist.next(), "Already at the last song");
    } else if (button == FIND) {
        show(searchByTitle(songs, textOf(searchBox)));
    } else if (button == SORT) {
        sortSongs(songs, TITLE);
        show(songs);
    } else if (button == WRAPPED) {
        show(topSongs(playlist));
    } else if (button == SHOW) {
        show(songs);
    }
}

void makeLabel(HWND window, string text, int x, int y, int w, int h) {
    CreateWindowA("STATIC", text.c_str(), WS_CHILD | WS_VISIBLE,
                  x, y, w, h, window, nullptr, nullptr, nullptr);
}

HWND makeTextBox(HWND window, int x, int y, int w, int h) {
    return CreateWindowA("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                         x, y, w, h, window, nullptr, nullptr, nullptr);
}

void makeButton(HWND window, int number, int x, int y) {
    CreateWindowA("BUTTON", "", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                  x, y, 50, 50, window, (HMENU)(INT_PTR)number, nullptr, nullptr);
}

void buildWindow(HWND window) {
    output = CreateWindowA("LISTBOX", "", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL,
                           20, 15, 300, 150, window, nullptr, nullptr, nullptr);
    status = CreateWindowA("STATIC", "", WS_CHILD | WS_VISIBLE,
                           20, 170, 300, 20, window, nullptr, nullptr, nullptr);

    makeButton(window, SHOW, 145, 200);
    makeButton(window, PREV, 80, 265);
    makeButton(window, PLAY, 145, 265);
    makeButton(window, NEXT, 210, 265);
    makeButton(window, WRAPPED, 145, 330);

    searchBox = makeTextBox(window, 20, 402, 180, 24);
    makeButton(window, FIND, 210, 390);
    makeButton(window, SORT, 270, 390);

    makeLabel(window, "Title", 20, 450, 80, 20);
    titleBox = makeTextBox(window, 105, 448, 150, 22);

    makeLabel(window, "Artist", 20, 478, 80, 20);
    artistBox = makeTextBox(window, 105, 476, 150, 22);

    makeLabel(window, "Genre", 20, 506, 80, 20);
    genreBox = makeTextBox(window, 105, 504, 150, 22);

    makeLabel(window, "Seconds", 20, 534, 80, 20);
    secondsBox = makeTextBox(window, 105, 532, 150, 22);

    makeLabel(window, "Rating 0-5", 20, 562, 80, 20);
    ratingBox = makeTextBox(window, 105, 560, 150, 22);

    makeButton(window, ADD, 270, 500);

    show(playlist.toVector());
}

wstring symbolOf(int button) {
    if (button == ADD) {
        return L"+";
    } else if (button == PREV) {
        return L"\u25C0\u25C0";
    } else if (button == PLAY) {
        return L"\u25B6";
    } else if (button == NEXT) {
        return L"\u25B6\u25B6";
    } else if (button == FIND) {
        return L"\u2315";
    } else if (button == SORT) {
        return L"\u2195";
    } else if (button == WRAPPED) {
        return L"\u2605";
    } else {
        return L"\u2261";
    }
}

void drawButton(DRAWITEMSTRUCT* item) {
    HDC dc = item->hDC;
    RECT area = item->rcItem;

    FillRect(dc, &area, (HBRUSH)GetStockObject(WHITE_BRUSH));

    if (item->itemState & ODS_SELECTED) {
        SelectObject(dc, GetStockObject(GRAY_BRUSH));
    } else {
        SelectObject(dc, GetStockObject(LTGRAY_BRUSH));
    }
    Ellipse(dc, area.left, area.top, area.right, area.bottom);

    wstring symbol = symbolOf(item->CtlID);
    SetBkMode(dc, TRANSPARENT);
    SelectObject(dc, symbolFont);
    DrawTextW(dc, symbol.c_str(), -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

LRESULT CALLBACK onEvent(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        buildWindow(window);
        return 0;
    }
    if (message == WM_DRAWITEM) {
        drawButton((DRAWITEMSTRUCT*)lParam);
        return 0;
    }
    if (message == WM_COMMAND) {
        int button = LOWORD(wParam);
        if (button != 0) {
            click(button);
            return 0;
        }
    }
    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}

void runGui() {
    loadSampleSongs(playlist);

    symbolFont = CreateFontA(20, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                             0, 0, 0, 0, "Segoe UI Symbol");

    WNDCLASSA wc = {};
    wc.lpfnWndProc = onEvent;
    wc.lpszClassName = "Playlist";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    RegisterClassA(&wc);

    CreateWindowA("Playlist", "Music Playlist", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                  100, 100, 360, 635, nullptr, nullptr, nullptr, nullptr);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}
