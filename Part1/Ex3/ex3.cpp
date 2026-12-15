#include <iostream>
#include <fstream>
#include <string>
#include "myqueue.h"
using namespace std;

struct Song {
    int preference; //1-vip, 2-regular, 3-low
    int duration; //seconds
    string name;
};

class PlaylistManager {
private:
    Queue<Song> vipQueue;
    Queue<Song> regularQueue;
    Queue<Song> lowQueue;
    Queue<Song> historyQueue;

    Song currentSong;
    int timeLeft;
    bool isPlaying;

public:
    PlaylistManager() {
        isPlaying = false;
        timeLeft = 0;
    } //constructor

    void add(Song song) { //ad song
        if (song.preference == 1)
            vipQueue.enqueue(song);
        else if (song.preference == 2)
            regularQueue.enqueue(song);
        else
            lowQueue.enqueue(song);
    }

    void play(ofstream& fout) { //play song
        if (isPlaying) {
            fout << "Already playing: " << currentSong.name << " " << timeLeft << " s" << endl;
            return;
        }
        if (!vipQueue.isEmpty()) {
            currentSong = vipQueue.dequeue();
        } else if (!regularQueue.isEmpty()) {
            currentSong = regularQueue.dequeue();
        } else if (!lowQueue.isEmpty()) {
            currentSong = lowQueue.dequeue();
        } else {
            fout << "No songs" << endl;
            return;
        }
        timeLeft = currentSong.duration;
        isPlaying = true;
        fout << "Now playing: " << currentSong.name << " " << currentSong.duration << " s" << endl;
    }

    void skip(int seconds, ofstream& fout) {
        if (!isPlaying) { //if nothing is playing
            fout << "No song" << endl;
            return;
        }
        if (seconds >= timeLeft) { //if the song finishes after skip
            fout << "Skipped " << seconds << "s; Song finished" << endl;
            historyQueue.enqueue(currentSong);
            isPlaying = false;
            timeLeft = 0;
        } else { //normal skip
            timeLeft -= seconds;
            fout << "Skipped " << seconds << "s; " << timeLeft << "s remaining" << endl;
        }
    }

    void replay(ofstream& fout) {
        if (historyQueue.isEmpty()) { //history is empty
            fout << "No song" << endl;
            return;
        }
        Queue<Song> aux;//auxiliary queue to store songs
        Song lastPlayed; //lastsong in history
        while (!historyQueue.isEmpty()) {
            lastPlayed = historyQueue.dequeue();
            aux.enqueue(lastPlayed);
        }//lastPlayed will be the last song from history
        while (!aux.isEmpty()) {
            historyQueue.enqueue(aux.dequeue());
        }//restore original history queue

        fout << "Replaying: " << lastPlayed.name << endl;
    }

    void remove(string name, ofstream& fout) {
        bool found = false;
        //adding auxiliary queues
        Queue<Song> newVipQueue;
        Queue<Song> newRegularQueue;
        Queue<Song> newLowQueue;
        while (!vipQueue.isEmpty()) {
            Song s = vipQueue.dequeue();
            if (s.name == name) {
                found = true;
            } else {
                newVipQueue.enqueue(s);
            }
        }
        while (!regularQueue.isEmpty()) {
            Song s = regularQueue.dequeue();
            if (s.name == name) {
                found = true;
            } else {
                newRegularQueue.enqueue(s);
            }
        }
        while (!lowQueue.isEmpty()) {
            Song s = lowQueue.dequeue();
            if (s.name == name) {
                found = true;
            } else {
                newLowQueue.enqueue(s);
            }
        } //we add in the auxiliary queues everything except the song we want to delete
        vipQueue = newVipQueue;
        regularQueue = newRegularQueue;
        lowQueue = newLowQueue; //swap queues
        if (found)
            fout << "Removed: " << name << endl;
        else
            fout << "Song not found: " << name << endl;
    }


    void show(ofstream& fout) { //display each queue
        Queue<Song> temp;

        fout << "Playlist:" << endl;
        fout << "Preference 1:";
        while (!vipQueue.isEmpty()) {
            Song s = vipQueue.dequeue();
            fout << " " << s.name << ",";
            temp.enqueue(s);
        }
        fout << endl;
        while (!temp.isEmpty())
            vipQueue.enqueue(temp.dequeue());
        fout << "Preference 2:";
        while (!regularQueue.isEmpty()) {
            Song s = regularQueue.dequeue();
            fout << " " << s.name << ",";
            temp.enqueue(s);
        }
        fout << endl;
        while (!temp.isEmpty())
            regularQueue.enqueue(temp.dequeue());
        fout << "Preference 3:";
        while (!lowQueue.isEmpty()) {
            Song s = lowQueue.dequeue();
            fout << " " << s.name << ",";
            temp.enqueue(s);
        }
        fout << endl;
        while (!temp.isEmpty())
            lowQueue.enqueue(temp.dequeue());
    }

    void history(ofstream& fout) { //display history
        fout << "History:" << endl;
        Queue<Song> temp;
        int count = 1;
        while (!historyQueue.isEmpty()) {
            Song s = historyQueue.dequeue();
            fout << count++ << ". " << s.name << endl;
            temp.enqueue(s);
        }
        while (!temp.isEmpty())
            historyQueue.enqueue(temp.dequeue());
    }
};

int main() { //testing
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    PlaylistManager songs;
    string comm;

    while (fin >> comm) {
        if (comm == "ADD") {
            Song s;
            fin >> s.preference >> s.duration >> s.name;
            songs.add(s);
        } else if (comm == "PLAY") {
            songs.play(fout);
        } else if (comm== "SKIP") {
            int seconds;
            fin >> seconds;
            songs.skip(seconds, fout);
        } else if (comm == "REPLAY") {
            songs.replay(fout);
        } else if (comm == "REMOVE") {
            string songName;
            fin >> songName;
            songs.remove(songName, fout);
        } else if (comm == "SHOW") {
            songs.show(fout);
        } else if (comm == "HISTORY") {
            songs.history(fout);
        }
    }
    fin.close();
    fout.close();
    return 0;
}
