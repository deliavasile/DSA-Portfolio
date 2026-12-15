#ifndef BST_H
#define BST_H

#include <iostream>
using namespace std;

//bst from lab
const int notCovered=0;
const int dragon=1;
const int covered=2;

template<typename T>
class BinarySearchTree {
public:
    BinarySearchTree<T> *root, *left_son, *right_son, *parent;
    T *pinfo;

    BinarySearchTree() { //constructor
        left_son = right_son = NULL;
        root = this;
        pinfo = NULL;
    }

    void setInfo(T info) {
        pinfo = new T;
        *pinfo = info;
    }

    void insert(T x) {
        if (pinfo == NULL)
            setInfo(x);
        else
            insert_rec(x);
    }

    void insert_rec(T x) {
        int next_son;
        if (x <= (*pinfo))
            next_son = 0;
        else
            next_son = 1;

        if (next_son == 0) {
            if (left_son == NULL) {
                left_son = new BinarySearchTree<T>;
                left_son->pinfo = new T;
                *(left_son->pinfo) = x;
                left_son->left_son = left_son->right_son = NULL;
                left_son->parent = this;
                left_son->root = root;
            } else
                left_son->insert_rec(x);
        } else {
            if (right_son == NULL) {
                right_son = new BinarySearchTree<T>;
                right_son->pinfo = new T;
                *(right_son->pinfo) = x;
                right_son->left_son = right_son->right_son = NULL;
                right_son->parent = this;
                right_son->root = root;
            } else
                right_son->insert_rec(x);
        }
    }

    int minDFS(int &nr) {
        if (this == NULL || pinfo == NULL) return covered; //is protected
        //recursively check children
        int left_state = (left_son != NULL) ? left_son->minDFS(nr) : covered; //covered if they dont exist
        int right_state = (right_son != NULL) ? right_son->minDFS(nr) : covered;

        if (left_state == notCovered || right_state == notCovered) { //place dragon if not covered
            nr++;
            return dragon;
        }

        if (left_state == dragon || right_state == dragon)
            return covered; //if child has dragon

        return notCovered;
    }

    int minDragons() {
        int nr = 0;
        if (minDFS(nr) == notCovered) //dfs
            nr++; //if the root is not covered, adds dragon
        return nr;
    }
};

#endif // BST_H
