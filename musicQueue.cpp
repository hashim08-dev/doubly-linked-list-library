#include "list.h"
#include "musicQueue.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <chrono>
#include <thread>
#include <new>
#include <cctype>
#include <string>

using namespace std::this_thread;
using namespace std::chrono;
using namespace std;

#ifdef _WIN32
#include <conio.h>
#else
inline int _kbhit() { return 0; }
inline int _getch() { return cin.get(); }
#endif

struct MusicQueue {
    dlist* playlist;
    ListIterator* currentSong;
};

QueueStatus createQueue(mq*& myPlaylist) {
    myPlaylist = new (nothrow) mq;
    if (myPlaylist == nullptr) return QUEUE_ERROR_ALLOCATION;
    myPlaylist->playlist = createList(sizeof(Song));
    myPlaylist->currentSong = nullptr;
    if (myPlaylist->playlist == nullptr) {
        delete myPlaylist;
        myPlaylist = nullptr;
        return QUEUE_ERROR_ALLOCATION;
    }
    return QUEUE_SUCCESS;
}

QueueStatus removeSong(mq* myPlaylist, int position) {
    if (myPlaylist == nullptr) {
        cout << "Queue doesn't exist!" << endl;
        return QUEUE_ERROR_NULL;
    }
    int size = getSize(myPlaylist->playlist);
    int pos = (position == -1) ? size : position;
    if (myPlaylist->currentSong != nullptr && pos >= 1 && pos <= size) {
        ListIterator* temp = createIterator(myPlaylist->playlist);
        if (temp != nullptr) {
            iteratorBegin(temp);
            for (int i = 1; i < pos; i++) iteratorNext(temp);
            if (iteratorValue(temp) == iteratorValue(myPlaylist->currentSong)) {
                if (iteratorNext(myPlaylist->currentSong) != LIST_SUCCESS && iteratorPrev(myPlaylist->currentSong) != LIST_SUCCESS) {
                    destroyIterator(myPlaylist->currentSong);
                }
            }
            destroyIterator(temp);
        }
    }
    ListStatus returnVal;
    if (position == -1) {
        returnVal = deleteTail(myPlaylist->playlist);
    }
    else {
        returnVal = deleteAt(myPlaylist->playlist, position);
    }
    if (returnVal == LIST_ERROR_NULL) {
        cout << "Queue doesn't exist!" << endl;
        return QUEUE_ERROR_NULL;
    }
    else if (returnVal == LIST_ERROR_NOT_FOUND) {
        cout << "Add songs to queue first!" << endl;
        return QUEUE_ERROR_NO_SONGS;
    }
    else if (returnVal == LIST_ERROR_INVALID_POSITION) {
        cout << "Invalid position!" << endl;
        return QUEUE_ERROR_INVALID_POSITION;
    }
    else {
        cout << "Removed song successfully!" << endl;
        return QUEUE_SUCCESS;
    }
}

QueueStatus addSong(mq* myPlaylist, const Song& song, int position) {
    if (myPlaylist == nullptr) {
        cout << "Queue doesn't exist!" << endl;
        return QUEUE_ERROR_NULL;
    }
    ListStatus returnVal;
    if (position == -1) {
        returnVal = insertTail(myPlaylist->playlist, &song);
    }
    else {
        returnVal = insertAt(myPlaylist->playlist, &song, position);
    }
    if (returnVal == LIST_ERROR_NULL) {
        cout << "Queue doesn't exist!" << endl;
        return QUEUE_ERROR_NULL;
    }
    else if (returnVal == LIST_ERROR_INVALID_POSITION) {
        cout << "Invalid position!" << endl;
        return QUEUE_ERROR_INVALID_POSITION;
    }
    else if (returnVal == LIST_ERROR_ALLOCATION) {
        cout << "Insufficient memory!" << endl;
        return QUEUE_ERROR_ALLOCATION;
    }
    else {
        cout << "Added " << song.title << " successfully" << endl;
    }
    return QUEUE_SUCCESS;
}

void displayQueue(const mq* myPlaylist) {
    if (myPlaylist == nullptr) {
        cout << "Queue doesn't exist!" << endl;
        return;
    }
    if (getSize(myPlaylist->playlist) == 0) {
        cout << "Queue is empty!" << endl;
        return;
    }
    ListIterator* iterator = createIterator(myPlaylist->playlist);
    if (iterator == nullptr) {
        cout << "Unable to create iterator!" << endl;
        return;
    }
    iteratorBegin(iterator);
    int position = 1;
    do {
        const Song* current = (const Song*)iteratorValue(iterator);
        cout << position << ". " << current->title << " by " << current->artist << " (" << current->duration / 60 << ":" << setw(2) << setfill('0') << current->duration % 60 << ")" << endl;
        cout << setfill(' ');
        position++;
    } while (iteratorNext(iterator) == LIST_SUCCESS);
    destroyIterator(iterator);
}

QueueStatus play(mq* myPlaylist) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    if (getSize(myPlaylist->playlist) == 0) return QUEUE_ERROR_NO_SONGS;
    if (myPlaylist->currentSong == nullptr) {
        myPlaylist->currentSong = createIterator(myPlaylist->playlist);
        if (myPlaylist->currentSong == nullptr) return QUEUE_ERROR_ALLOCATION;
        iteratorBegin(myPlaylist->currentSong);
    }
    ListStatus returnVal = LIST_SUCCESS;
    char key = ' ';
    while (returnVal == LIST_SUCCESS && key != 'e') {
        const Song* current = (const Song*)iteratorValue(myPlaylist->currentSong);
        cout << current->title << " by " << current->artist << " (" << current->duration / 60 << ":" << setw(2) << setfill('0') << current->duration % 60 << ")" << endl;
        cout << setfill(' ');
        cout << "[";
        for (int i = 1; i <= 60; i++) {
            cout << "-";
        }
        cout << "]\r[";
        int i = 0;
        bool paused = 0;
        key = ' ';
        do {
            if (_kbhit()) {
                key = (char)tolower(_getch());
                if (key == 'p') paused = !paused;
                if (key == 'n') {
                    cout << endl;
                    returnVal = iteratorNext(myPlaylist->currentSong);
                    break;
                }
                if (key == 'b') {
                    cout << endl;
                    returnVal = iteratorPrev(myPlaylist->currentSong);
                    if (returnVal == LIST_END) returnVal = LIST_SUCCESS;
                    break;
                }
                if (key == 'e') break;
            }
            if (!paused) {
                sleep_for(milliseconds(100));
                cout << "=";
                i++;
            }
            if (i == 60) {
                cout << endl;
                returnVal = iteratorNext(myPlaylist->currentSong);
            }
        } while (i < 60);
    }
    cout << endl;
    if (returnVal == LIST_END) return END_OF_QUEUE;
    return returnVal == LIST_SUCCESS ? QUEUE_SUCCESS : QUEUE_ERROR_INVALID_POSITION;
}
