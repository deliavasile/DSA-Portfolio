#include <iostream>
#include <string>
#include "mystack.h"
using namespace std;
#define NMAX 100

struct operation {
    string command; //for insert and delete functions
    int position;
    string text;
};

string txt = "";
Stack<operation> undo_ds; //undo stack
Stack<operation> redo_ds; //redo stack

void insert_text(int poz, string s) {
    txt.insert(poz, s);
    undo_ds.push({"insert", poz, s}); //add a new elem in the undo stack
    redo_ds = Stack<operation>(); //clear redo stack
    cout << txt << endl;
}

void delete_text(int poz, int n){
    string deletedText = txt.substr(poz, n);
    txt.erase(poz, n);
    undo_ds.push({"delete", poz, deletedText}); //add a new elem in the undo stack
    redo_ds = Stack<operation>(); //clear redo stack
    cout << txt << endl;
}

void undo() {
    if (undo_ds.isEmpty()) {
        cout << "nothing to undo" << endl;
    }
    operation op = undo_ds.pop();
    if (op.command == "insert") {
        txt.erase(op.position, op.text.length()); //erase what we added before
        redo_ds.push({"insert", op.position, op.text}); //add a new elem in the redo stack
    } else if (op.command == "delete") {
        txt.insert(op.position, op.text); //add what we deleted before
        redo_ds.push({"delete", op.position, op.text}); //add a new elem in the redo stack
    }
    cout << txt << endl;
}

void redo() {
    if (redo_ds.isEmpty()) {
        cout << "nothing to redo" << endl;
    }
    operation op = redo_ds.pop();
    if (op.command == "insert") {
        txt.insert(op.position, op.text); //redo the insert operation
        undo_ds.push({"insert", op.position, op.text}); //add a new elem in the undo stack
    } else if (op.command == "delete") {
        txt.erase(op.position, op.text.length()); //redo the delete operation
        undo_ds.push({"delete", op.position, op.text}); //add a new elem in the undo stack
    }
    cout << txt << endl;
}

int main() { //testing
    string input;
    while (cin >> input) {
        if (input == "insert") {
            int poz;
            string s;
            cin >> poz;
            cin.ignore();
            getline(cin, s);
            insert_text(poz, s);
        }
        else if (input == "delete") {
            int poz, n;
            cin >> poz >> n;
            delete_text(poz, n);
        }
        else if (input == "undo") {
            undo();
        }
        else if (input == "redo") {
            redo();
        }
        else if (input == "exit") {
            break;
        }
        else {
            cout << "invalid input" <<endl;
        }
    }
    /* input ex
     * insert 0 Article
     * delete 1 2
     * undo
     * redo
     */
    return 0;
}
