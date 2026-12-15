
#ifndef MYSTACK_H
#define MYSTACK_H
using namespace std;
#define NMAX 10

template<typename T>
class Stack {
private:
    T stackArray[NMAX];
    int topLevel; //top of the stack
public:
    void push(T x) { //adds an element
        if (topLevel >= NMAX - 1) {
            cout << "The stack is full.\n";
            return; //nothing happens
        }
        stackArray[++topLevel] = x; //the index of the last element increases; we put the value of the new element in the stack array
    }
    int isEmpty() {
        return topLevel < 0;
    }
    T pop() {
        //extracts an element from the stack array and returns the new top
        if (isEmpty()) {
            cout << "The stack is empty!\n";
            T x;
            return x;
        } //the topLevel decreases and the new top is changed
        return stackArray[topLevel--];
    }
    T peek() {
        //returns the top of the stack
        if (isEmpty()) {
            cout << "The stack is empty!\n";
            T x;
            return x;
        }
        return stackArray[topLevel];
    }
    Stack() { topLevel = -1; } //constructor; the stack is empty in the beginning
    ~Stack(){ } //destructor
};

#endif
