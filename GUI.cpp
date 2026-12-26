// iPod-style window: a screen, a round click wheel and symbol buttons
#include <windows.h>
#include <string>
#include <cstdlib>
#include "Integration.h"
#include "SearchingSorting.h"
#include "Wrapped.h"
using namespace std;

static Playlist playlist;
static HWND boxes[5], searchBox, output, status;

// Button numbers
enum { ADD = 1, PREV, PLAY, NEXT, FIND, SORT, WRAPPED, SHOW };

static string textOf(HWND box) {
    char buffer[200];
    GetWindowTextA(box, buffer, sizeof(buffer));
    return buffer;
}

static void say(const string& message) { SetWindowTextA(status, message.c_str()); }

// Put songs in the list on screen
static void show(const vector<Song>& songs) {
    SendMessageA(output, LB_RESETCONTENT, 0, 0);
    for (const Song& s : songs) {
        string line = s.title + " - " + s.artist + " | " + s.genre
                    + " | " + to_string(s.rating).substr(0, 3)
                    + " | x" + to_string(s.playCount);
        SendMessageA(output, LB_ADDSTRING, 0, (LPARAM)line.c_str());
    }
    say(to_string(songs.size()) + " song(s)");
}

static void playing(const Song* s, const string& otherwise) {
    if (s == nullptr) { say(otherwise); return; }
    show(playlist.toVector());                     // refresh play counts
    say("Playing: " + s->title + " - " + s->artist);
}

// Runs when a button is clicked
static void click(int button) {
    vector<Song> songs = playlist.toVector();
    string key = textOf(searchBox);

    if (button == ADD) {
        string title = textOf(boxes[0]);
        int seconds = atoi(textOf(boxes[3]).c_str());
        double rating = atof(textOf(boxes[4]).c_str());
        if (title.empty() || seconds < 0 || rating < 0 || rating > 5) { say("Invalid song"); return; }
        playlist.append(Song(title, textOf(boxes[1]), textOf(boxes[2]), seconds, rating));
        show(playlist.toVector());
    }
    else if (button == PREV) playing(playlist.previous(), "Already at the first song");
    else if (button == PLAY) playing(playlist.play(), "Playlist is empty");
    else if (button == NEXT) playing(playlist.next(), "Already at the last song");
    else if (button == FIND) show(searchByTitle(songs, key));
    else if (button == SORT) { sortSongs(songs, SortBy::TITLE); show(songs); }
    else if (button == WRAPPED) show(topSongs(playlist));
    else if (button == SHOW) show(songs);
}

// Creates one control (label, text box, button or list)
static HWND make(HWND parent, const char* type, const char* text, int x, int y,
                 int w, int h, int id = 0, DWORD style = 0) {
    return CreateWindowA(type, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h,
                         parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
}

// A button that we draw ourselves (see drawButton)
static void button(HWND parent, int id, int x, int y) {
    make(parent, "BUTTON", "", x, y, 50, 50, id, BS_OWNERDRAW);
}

// Draws one round button with its symbol
static void drawButton(const DRAWITEMSTRUCT* item) {
    // same order as the button numbers: add, previous, play, next, find, sort, wrapped, show all
    const wchar_t* symbols[] = {L"+", L"\u25C0\u25C0", L"\u25B6", L"\u25B6\u25B6",
                                L"\u2315", L"\u2195", L"\u2605", L"\u2261"};
    HDC dc = item->hDC;
    RECT r = item->rcItem;
    bool pressed = item->itemState & ODS_SELECTED;

    FillRect(dc, &r, (HBRUSH)GetStockObject(WHITE_BRUSH));
    SelectObject(dc, GetStockObject(pressed ? GRAY_BRUSH : LTGRAY_BRUSH));
    Ellipse(dc, r.left, r.top, r.right, r.bottom);              // the circle
    SetBkMode(dc, TRANSPARENT);
    static HFONT font = CreateFontA(20, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                                    0, 0, 0, 0, "Segoe UI Symbol");  // has the symbols
    SelectObject(dc, font);
    DrawTextW(dc, symbols[item->CtlID - 1], -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

// Windows calls this whenever something happens to the window
static LRESULT CALLBACK onEvent(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {                    // build the screen
        output = make(window, "LISTBOX", "", 20, 15, 300, 150, 0, WS_BORDER | WS_VSCROLL);
        status = make(window, "STATIC", "", 20, 170, 300, 20);

        button(window, SHOW, 145, 200);            // top of the wheel
        button(window, PREV, 80, 265);             // left
        button(window, PLAY, 145, 265);            // centre
        button(window, NEXT, 210, 265);            // right
        button(window, WRAPPED, 145, 330);         // bottom

        searchBox = make(window, "EDIT", "", 20, 402, 180, 24, 0, WS_BORDER | ES_AUTOHSCROLL);
        button(window, FIND, 210, 390);
        button(window, SORT, 270, 390);

        const char* labels[5] = {"Title", "Artist", "Genre", "Seconds", "Rating 0-5"};
        for (int i = 0; i < 5; i++) {
            make(window, "STATIC", labels[i], 20, 450 + i * 28, 80, 20);
            boxes[i] = make(window, "EDIT", "", 105, 448 + i * 28, 150, 22, 0, WS_BORDER | ES_AUTOHSCROLL);
        }
        button(window, ADD, 270, 500);
        show(playlist.toVector());
    }
    else if (message == WM_DRAWITEM) drawButton((DRAWITEMSTRUCT*)lParam);
    else if (message == WM_COMMAND && LOWORD(wParam) != 0) click(LOWORD(wParam));
    else if (message == WM_DESTROY) PostQuitMessage(0);
    else return DefWindowProcA(window, message, wParam, lParam);
    return 0;
}

void runGui() {
    loadSampleSongs(playlist);

    WNDCLASSA wc = {};
    wc.lpfnWndProc = onEvent;
    wc.lpszClassName = "Playlist";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    RegisterClassA(&wc);
    CreateWindowA("Playlist", "Music Playlist", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                  100, 100, 360, 635, nullptr, nullptr, nullptr, nullptr);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) { // wait for clicks
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}
