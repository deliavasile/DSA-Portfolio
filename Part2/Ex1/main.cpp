#include <iostream>
#include <cstring>
#include <math.h>
#include "graph.h"

using namespace std;

int k, n, nodes; //number of nodes
Graph<char*, int>* g;
char result[MAX_NODES + 10]; //final result
int poz = 0; //index in the result array

int indexNode(const char* val) { //converts string to an int index
    int i = 0;
    for (int j = 0; j < n - 1; ++j)
        i = i * k + (val[j] - '0');
    return i;
}

void dfs(int u) { //dfs function
    for (int c = 0; c < k; ++c) {
        char nextVal[MAX_LABEL];
        strcpy(nextVal, g->getNodeInfo(u)); //copy current value
        nextVal[n - 1] = '0' + c; //add digit to the end
        nextVal[n] = '\0'; //null

        int v = indexNode(nextVal + 1); //target node index

        if (g->hasEdge(u, v) && !g->isEdgeUsed(u, v)) { //if the edge hasnt been visited
            g->markEdgeUsed(u, v); //mark as visited
            dfs(v); //recursion
            result[poz++] = '0' + c;
        }
    }
}

int main() {
    cout << "Enter the lenght of the password(n): ";
    cin >> n;
    cout << "Enter k (digits from 0 to k-1): ";
    cin >> k;

    nodes = (int)pow(k, n - 1); //compute total number of nodes
    if (n < 1 || n > 4 || k < 1 || k > 10 || nodes > MAX_NODES) {
        cout << "Invalid input." << "\n";
        return 1;
    }

    if (n == 1) { //case for n=1
        for (int i = 0; i < k; ++i)
            result[poz++] = '0' + i;
        result[poz] = '\0';
        cout << "Generated sequence: " << result << "\n";
        return 0;
    }

    g = new Graph<char*, int>(nodes); //create the graph

    // generate nodes and store them
    for (int i = 0; i < nodes; ++i) {
        char* val = new char[MAX_LABEL];
        int x = i;
        for (int j = n - 2; j >= 0; --j) {
            val[j] = '0' + (x % k); //convert to base k
            x /= k;
        }
        val[n - 1] = '\0';
        g->setNodeInfo(i, val); //save value
    }

    // add edges
    for (int i = 0; i < nodes; ++i) {
        for (int c = 0; c < k; ++c) {
            char nextVal[MAX_LABEL];
            strcpy(nextVal, g->getNodeInfo(i)); //copy current
            nextVal[n - 1] = '0' + c; //add digit
            nextVal[n] = '\0';
            int v = indexNode(nextVal + 1); //get node
            g->addEdge(i, v); //add edge
        }
    }

    dfs(0); //dfs traversal from node 0
    for (int i = 0; i < n - 1; ++i) //add the first nodes value to the end of the result
        result[poz++] = g->getNodeInfo(0)[i];
    result[poz] = '\0';

    // reverse the result
    for (int i = 0; i < poz / 2; ++i) {
        char tmp = result[i];
        result[i] = result[poz - 1 - i];
        result[poz - 1 - i] = tmp;
    }

    cout << "Generated sequence: " << result << "\n";

    delete g;
    return 0;
}
