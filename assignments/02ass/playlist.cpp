#include <iostream>
using namespace std;

struct SongNode{
    int songID;
    string title;
    string artist;
    double duration;
    SongNode* next;
};

class Playlist{
    public:
        SongNode* head;
        SongNode* tail;
    
    // constructor
    Playlist(){
        head = nullptr;
        tail = nullptr;
    }

    void addPrioritySong(int songID, string title, string artist, double duration){
            // init a new song
        SongNode* newSong = new SongNode;
        newSong->songID   = songID;
        newSong->title    = title;
        newSong->artist   = artist;
        newSong->duration = duration;

            // put in start
        newSong->next = head;
        head = newSong;
        if(tail==nullptr){  // if list empty:
            tail = newSong; // this is last song aswell
        }
    }

    void addSong(int songID, string title, string artist, double duration){
            // init a new song
        SongNode* newSong = new SongNode;
        newSong->songID   = songID;
        newSong->title    = title;
        newSong->artist   = artist;
        newSong->duration = duration;
        newSong->next     = nullptr;

        // put at end
        if(head==nullptr){ // if list empty
            head = newSong; // newSong is start
        }
        else{ // if not empty, point end to newSong
            tail->next = newSong;
        }
        
        // now newSong is end
        tail = newSong;
    }

    void playNext(){ // removes and displays head song, dealloc mem
        if(head!=nullptr){
                // first display
            cout<<"> Now playing: <"<<head->title<<
                  "> by <"<<head->artist<<
                  "> ID: <"<<head->songID<<">\n";
            
                // then remove & delete
            SongNode* temp = head;
            head = head->next; // works if now empty
            delete temp;
        }
        else{
            cout<<"> Playlist empty, nothing to play.\n";
        }
    }

    void removeSong(int songID){
        SongNode* loc = head;
        SongNode* ploc = nullptr;

        while(loc!=nullptr){
            if(loc->songID == songID){ // when found
                if(loc!=head){
                    if(loc!=tail){         // not first, not last
                        ploc->next = loc->next; // skip links over it
                    }else{                 // last but not first
                        ploc->next = nullptr;   // prev is tail
                        tail = ploc;
                    }
                }else{                   
                    if(loc!=tail){         // first but not last
                        head = loc->next;    // move head fwd
                    }else{                 // first and last
                        head = nullptr;      // empty list
                        tail = nullptr;
                    }
                }             
                delete loc;
                cout << "> Song deleted.\n";
                return;
            }

            ploc = loc;
            loc = loc->next;
        }
        cout << "> Song not found.\n";
    }

    void reversePlaylist(){
        if(head==nullptr || head==tail){ 
            return; // empty or singleton, already reversed

        }else{ 
                // tracking pointers
            SongNode* f = nullptr; // former 
            SongNode* c = head;    // current 
            SongNode* l = head;    // latter

                // reversal algorithm:
            do{
                l = l->next;
                c->next = f;
                f = c;
                c = l;
            }while(l != nullptr);

                // relabel head & tail, f acts as temp
            tail = head;
            head = f;
        }
    }

    void displayPlaylist(){
        if(head==nullptr){
            cout << "> Playlist empty.\n";
        }else{
            double runtime = 0.0;
            cout<<"> Queue";
            SongNode* loc = head;
            while(loc!=nullptr){    // if not at end
                cout<<" - <"<<loc->title<<">"; // print song
                runtime += loc->duration; // add duration to runtime
                loc = loc->next;            // next song
            }
            cout<<"\n> Total runtime: "<<runtime<<endl;
        }
    }

    // destructor
    ~Playlist(){
        if(head==nullptr){ // if list empty
            return;           // do nothing
        }else{
            while(head!=nullptr){
                removeSong(head->songID);
            }
        }
    }
};

int main(){
    int choice, songID; // init choice and song vars
    string title, artist;
    double duration;
    Playlist list;      // init playlist
    do{
        cout<<                          // menu
        "\n--- Playlist Menu ---\n"<<
        "1. Add Song to End\n"<<
        "2. Add Song to Start\n"<<
        "3. Play Next Song\n"<<
        "4. Remove Song by ID\n"<<
        "5. Reverse Playlist\n"<<
        "6. Display Playlist\n"<<
        "7. Delete Playlist\n"<<
        "0. Quit Program\n"<<
        "\n> Enter choice: ";
        
        cin >> choice;

        switch (choice)
        {
        case 1:
                // take inputs
            cout << "Enter song name: ";
            cin >> ws;
            getline(cin, title);

            cout << "Enter artist name: ";
            getline(cin, artist);

            cout << "Enter song ID: ";
            cin >> songID;

            cout << "Enter song duration: ";
            cin >> duration;

            list.addSong(songID, title, artist, duration);
            break;
        
        case 2:
                // take inputs
            cout << "Enter song name: ";
            cin >> ws;
            getline(cin, title);

            cout << "Enter artist name: ";
            cin >> ws;
            getline(cin, artist);

            cout << "Enter song ID: ";
            cin >> songID;

            cout << "Enter song duration: ";
            cin >> duration;

            list.addPrioritySong(songID, title, artist, duration);
            break;

        case 3:
            list.playNext();
            break;
        
        case 4:
            cout << "Enter songID to remove: ";
            cin >> songID;
            list.removeSong(songID);
            break;

        case 5:
            list.reversePlaylist();
            break;
        
        case 6:
            list.displayPlaylist();
            break;
        
        case 7:
            list.~Playlist();
            break;
        
        default:
            break;
        }

    }while(choice!=0);
    return 0;
}