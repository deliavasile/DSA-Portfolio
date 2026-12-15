#include <iostream>
#include "bst.h"

using namespace std;

int main() {
    //testing(example 2)
    BinarySearchTree<int>* root = new BinarySearchTree<int>();
    root->insert(0); // root node
    root->left_son = new BinarySearchTree<int>(); //left child of the root node
    root->left_son->parent = root;
    root->left_son->root = root;
    root->left_son->setInfo(0);

    root->left_son->left_son = new BinarySearchTree<int>();
    root->left_son->left_son->parent = root->left_son;
    root->left_son->left_son->root = root;
    root->left_son->left_son->setInfo(0); //left child of the previous child

    root->left_son->left_son->right_son = new BinarySearchTree<int>();
    root->left_son->left_son->right_son->parent = root->left_son->left_son;
    root->left_son->left_son->right_son->root = root;
    root->left_son->left_son->right_son->setInfo(0); //right child of the previous child

    int result = root->minDragons();
    cout << "Minimum number of dragons needed: " << result << endl;

    return 0;
}
