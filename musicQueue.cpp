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

QueueStatus moveSongTo(mq* myPlaylist, int from, int to) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    int size = getSize(myPlaylist->playlist);
    if (from < 1 || from > size || to < 1 || to > size)
        return QUEUE_ERROR_INVALID_POSITION;
    if (from == to) return QUEUE_SUCCESS;
    ListIterator* iterator = createIterator(myPlaylist->playlist);
    if (iterator == nullptr) return QUEUE_ERROR_ALLOCATION;
    iteratorBegin(iterator);
    int position = 1;
    while (position < from) {
        iteratorNext(iterator);
        position++;
    }
    const Song* song = (const Song*)iteratorValue(iterator);
    bool wasPlaying = (myPlaylist->currentSong != nullptr &&
        iteratorValue(myPlaylist->currentSong) == iteratorValue(iterator));
    ListStatus returnVal;
    if (to < from) {
        returnVal = insertAt(myPlaylist->playlist, song, to);
        if (returnVal == LIST_SUCCESS) returnVal = deleteAt(myPlaylist->playlist, from + 1);
    }
    else {
        returnVal = insertAt(myPlaylist->playlist, song, to + 1);
        if (returnVal == LIST_SUCCESS) returnVal = deleteAt(myPlaylist->playlist, from);
    }
    destroyIterator(iterator);
    if (returnVal == LIST_SUCCESS && wasPlaying) {
        destroyIterator(myPlaylist->currentSong);
        myPlaylist->currentSong = createIterator(myPlaylist->playlist);
        if (myPlaylist->currentSong != nullptr) {
            iteratorBegin(myPlaylist->currentSong);
            for (int i = 1; i < to; i++) iteratorNext(myPlaylist->currentSong);
        }
    }
    return returnVal == LIST_SUCCESS ? QUEUE_SUCCESS : QUEUE_ERROR_INVALID_POSITION;
}

QueueStatus deleteQueue(mq*& myPlaylist) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    destroyIterator(myPlaylist->currentSong);
    if (destroyList(myPlaylist->playlist) == LIST_ERROR_NULL) return QUEUE_ERROR_NULL;
    delete myPlaylist;
    myPlaylist = nullptr;
    return QUEUE_SUCCESS;
}

QueueStatus searchAndPlay(mq* myPlaylist, const string& name) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    if (getSize(myPlaylist->playlist) == 0) return QUEUE_ERROR_NO_SONGS;
    ListIterator* iterator = createIterator(myPlaylist->playlist);
    if (iterator == nullptr) return QUEUE_ERROR_ALLOCATION;
    iteratorBegin(iterator);
    bool found = false;
    ListStatus status = LIST_SUCCESS;
    while (!found && status == LIST_SUCCESS) {
        const Song* song = (const Song*)iteratorValue(iterator);
        int i = 0;
        while (i < (int)name.size() && song->title[i] != '\0' &&
            tolower((unsigned char)name[i]) == tolower((unsigned char)song->title[i])) {
            i++;
        }
        found = (i == (int)name.size() && song->title[i] == '\0');
        if (!found) status = iteratorNext(iterator);
    }
    if (!found) {
        destroyIterator(iterator);
        return QUEUE_ERROR_NOT_FOUND;
    }
    destroyIterator(myPlaylist->currentSong);
    myPlaylist->currentSong = iterator;
    return play(myPlaylist);
}

QueueStatus reverseQueue(mq* myPlaylist) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    if (reverseList(myPlaylist->playlist) == LIST_ERROR_NULL) return QUEUE_ERROR_NULL;
    return QUEUE_SUCCESS;
}

static int compareSongs(const Song& a, const Song& b, int sortBy) {
    if (sortBy == 3) return (a.duration > b.duration) - (a.duration < b.duration);
    const char* x = (sortBy == 1) ? a.title : a.artist;
    const char* y = (sortBy == 1) ? b.title : b.artist;
    int i = 0;
    while (x[i] != '\0' && y[i] != '\0' &&
        tolower((unsigned char)x[i]) == tolower((unsigned char)y[i])) {
        i++;
    }
    return tolower((unsigned char)x[i]) - tolower((unsigned char)y[i]);
}

QueueStatus sortQueue(mq* myPlaylist, int sortBy) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    if (sortBy < 1 || sortBy > 3) return QUEUE_ERROR_NULL;
    int size = getSize(myPlaylist->playlist);
    if (size == 0) return QUEUE_ERROR_NO_SONGS;
    if (size == 1) return QUEUE_SUCCESS;
    Song* songs = new (nothrow) Song[size];
    if (songs == nullptr) return QUEUE_ERROR_ALLOCATION;
    bool* isCurrent = new (nothrow) bool[size];
    if (isCurrent == nullptr) {
        delete[] songs;
        return QUEUE_ERROR_ALLOCATION;
    }
    ListIterator* iterator = createIterator(myPlaylist->playlist);
    if (iterator == nullptr) {
        delete[] songs;
        delete[] isCurrent;
        return QUEUE_ERROR_ALLOCATION;
    }
    iteratorBegin(iterator);
    for (int i = 0; i < size; i++) {
        songs[i] = *(const Song*)iteratorValue(iterator);
        isCurrent[i] = (myPlaylist->currentSong != nullptr &&
            iteratorValue(iterator) == iteratorValue(myPlaylist->currentSong));
        iteratorNext(iterator);
    }
    destroyIterator(iterator);
    for (int i = 0; i < size - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < size; j++) {
            if (compareSongs(songs[j], songs[smallest], sortBy) < 0) smallest = j;
        }
        if (smallest != i) {
            Song tempSong = songs[i];
            songs[i] = songs[smallest];
            songs[smallest] = tempSong;
            bool tempFlag = isCurrent[i];
            isCurrent[i] = isCurrent[smallest];
            isCurrent[smallest] = tempFlag;
        }
    }
    bool hadCurrent = (myPlaylist->currentSong != nullptr);
    destroyIterator(myPlaylist->currentSong);
    clearList(myPlaylist->playlist);
    QueueStatus result = QUEUE_SUCCESS;
    for (int i = 0; i < size && result == QUEUE_SUCCESS; i++) {
        if (insertTail(myPlaylist->playlist, &songs[i]) != LIST_SUCCESS) {
            result = QUEUE_ERROR_ALLOCATION;
        }
    }
    if (result == QUEUE_SUCCESS && hadCurrent) {
        myPlaylist->currentSong = createIterator(myPlaylist->playlist);
        if (myPlaylist->currentSong != nullptr) {
            iteratorBegin(myPlaylist->currentSong);
            int index = 0;
            while (index < size && !isCurrent[index]) index++;
            for (int i = 0; i < index; i++) iteratorNext(myPlaylist->currentSong);
        }
    }
    delete[] songs;
    delete[] isCurrent;
    return result;
}

static const char* FILE_NAME = "playlist.dat";

QueueStatus saveSongs(const mq* myPlaylist) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    ofstream file(FILE_NAME, ios::binary);
    if (!file) return QUEUE_ERROR_FILE;
    if (getSize(myPlaylist->playlist) > 0) {
        ListIterator* iterator = createIterator(myPlaylist->playlist);
        if (iterator == nullptr) return QUEUE_ERROR_ALLOCATION;
        iteratorBegin(iterator);
        do {
            const Song* current = (const Song*)iteratorValue(iterator);
            file.write((const char*)current, sizeof(Song));
        } while (iteratorNext(iterator) == LIST_SUCCESS);
        destroyIterator(iterator);
    }
    if (!file) return QUEUE_ERROR_FILE;
    return QUEUE_SUCCESS;
}

QueueStatus loadSongs(mq* myPlaylist) {
    if (myPlaylist == nullptr) return QUEUE_ERROR_NULL;
    ifstream file(FILE_NAME, ios::binary);
    if (!file) return QUEUE_ERROR_FILE;
    clearList(myPlaylist->playlist);
    destroyIterator(myPlaylist->currentSong);
    Song song;
    while (file.read((char*)&song, sizeof(Song))) {
        QueueStatus status = addSong(myPlaylist, song);
        if (status != QUEUE_SUCCESS) return status;
    }
    return QUEUE_SUCCESS;
}