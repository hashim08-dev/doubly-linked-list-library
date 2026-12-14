#include "musicQueue.h"
#include <iostream>
#include <string>
using namespace std;

int readInt(const string& prompt) {
    int value;
    cout << prompt;
    cin >> value;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number: ";
        cin >> value;
    }
    cin.ignore(1000, '\n');
    return value;
}

void readText(char* dest, int size) {
    int i = 0;
    char c = ' ';
    cin.get(c);
    while (cin && c != '\n') {
        if (i < size - 1) {
            dest[i] = c;
            i++;
        }
        cin.get(c);
    }
    dest[i] = '\0';
}

void readSong(Song& song) {
    cout << "Title: ";
    readText(song.title, 100);
    cout << "Artist: ";
    readText(song.artist, 100);
    song.duration = readInt("Duration in seconds: ");
    if (song.duration < 0) song.duration = 0;
}

void showStatus(QueueStatus status) {
    switch (status) {
    case QUEUE_SUCCESS:
        cout << "-> QUEUE_SUCCESS" << endl;
        break;
    case QUEUE_ERROR_NULL:
        cout << "-> QUEUE_ERROR_NULL" << endl;
        break;
    case QUEUE_ERROR_ALLOCATION:
        cout << "-> QUEUE_ERROR_ALLOCATION" << endl;
        break;
    case END_OF_QUEUE:
        cout << "-> END_OF_QUEUE" << endl;
        break;
    case QUEUE_ERROR_NO_SONGS:
        cout << "-> QUEUE_ERROR_NO_SONGS" << endl;
        break;
    case QUEUE_ERROR_INVALID_POSITION:
        cout << "-> QUEUE_ERROR_INVALID_POSITION" << endl;
        break;
    case QUEUE_ERROR_NOT_FOUND:
        cout << "-> QUEUE_ERROR_NOT_FOUND" << endl;
        break;
    case QUEUE_ERROR_FILE:
        cout << "-> QUEUE_ERROR_FILE" << endl;
        break;
    }
}

void printMenu() {
    cout << endl;
    cout << "===== MUSIC QUEUE =====" << endl;
    cout << " 1. Add song (end)" << endl;
    cout << " 2. Add song (at position)" << endl;
    cout << " 3. Remove song (last)" << endl;
    cout << " 4. Remove song (at position)" << endl;
    cout << " 5. Move song" << endl;
    cout << " 6. Display queue" << endl;
    cout << " 7. Play (p = pause, n = next, b = back, e = exit)" << endl;
    cout << " 8. Search and play" << endl;
    cout << " 9. Delete queue" << endl;
    cout << "10. Create queue" << endl;
    cout << "11. Reverse queue" << endl;
    cout << "12. Save playlist to file" << endl;
    cout << "13. Load playlist from file" << endl;
    cout << "14. Sort queue" << endl;
    cout << " 0. Exit" << endl;
}

int main() {
    mq* queue = nullptr;
    showStatus(createQueue(queue));
    int choice;
    do {
        printMenu();
        choice = readInt("Choice: ");
        switch (choice) {
        case 1: {
            Song song;
            readSong(song);
            showStatus(addSong(queue, song));
            break;
        }
        case 2: {
            Song song;
            readSong(song);
            int position = readInt("Position: ");
            showStatus(addSong(queue, song, position));
            break;
        }
        case 3:
            showStatus(removeSong(queue));
            break;
        case 4: {
            int position = readInt("Position: ");
            showStatus(removeSong(queue, position));
            break;
        }
        case 5: {
            int from = readInt("Move from position: ");
            int to = readInt("Move to position: ");
            showStatus(moveSongTo(queue, from, to));
            break;
        }
        case 6:
            displayQueue(queue);
            break;
        case 7:
            showStatus(play(queue));
            break;
        case 8: {
            string name;
            cout << "Title to search: ";
            getline(cin, name);
            showStatus(searchAndPlay(queue, name));
            break;
        }
        case 9:
            showStatus(deleteQueue(queue));
            break;
        case 10:
            if (queue != nullptr) {
                cout << "Queue already exists, delete it first." << endl;
            }
            else {
                showStatus(createQueue(queue));
            }
            break;
        case 11:
            showStatus(reverseQueue(queue));
            break;
        case 12:
            showStatus(saveSongs(queue));
            break;
        case 13:
            showStatus(loadSongs(queue));
            break;
        case 14: {
            int sortBy = readInt("Sort by (1 = title, 2 = artist, 3 = duration): ");
            if (sortBy < 1 || sortBy > 3) {
                cout << "Invalid sort option!" << endl;
            }
            else {
                showStatus(sortQueue(queue, sortBy));
                displayQueue(queue);
            }
            break;
        }
        case 0:
            cout << "Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
            break;
        }
    } while (choice != 0);
    if (queue != nullptr) deleteQueue(queue);
    return 0;
}