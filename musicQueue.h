#pragma once
#include <string>

typedef struct MusicQueue mq;

struct Song {
    char title[100] = { '\0' };
    char artist[100] = { '\0' };
    int duration = 0; //seconds
};

enum QueueStatus {
    QUEUE_SUCCESS,
    QUEUE_ERROR_NULL,
    QUEUE_ERROR_ALLOCATION,
    END_OF_QUEUE,
    QUEUE_ERROR_NO_SONGS,
    QUEUE_ERROR_INVALID_POSITION,
    QUEUE_ERROR_NOT_FOUND,
    QUEUE_ERROR_FILE
};

QueueStatus createQueue(mq*& myPlaylist);
QueueStatus addSong(mq* myPlaylist, const Song& song, int position = -1);
QueueStatus removeSong(mq* myPlaylist, int position = -1);
QueueStatus moveSongTo(mq* myPlaylist, int from, int to);
QueueStatus play(mq* myPlaylist);
QueueStatus deleteQueue(mq*& myPlaylist);
QueueStatus searchAndPlay(mq* myPlaylist, const std::string& name);
QueueStatus saveSongs(const mq* myPlaylist);
QueueStatus loadSongs(mq* myPlaylist);
QueueStatus reverseQueue(mq* myPlaylist);
QueueStatus sortQueue(mq* myPlaylist, int sortBy);
void displayQueue(const mq* myPlaylist);