
#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NODES 4096
#define MAX_LABEL 10
//graph header from lab
template<typename TnodeInfo, typename TedgeInfo>
class Graph {
public:
    int N;
    char **A;
    TnodeInfo *nodeInfo;
    TedgeInfo **edgeInfo;

    Graph(int numNodes) {
        N = numNodes;

        A = new char*[N];
        for (int i = 0; i < N; i++) {
            A[i] = new char[N];
            for (int j = 0; j < N; j++) A[i][j] = 0;
        }

        nodeInfo = new TnodeInfo[N];
        edgeInfo = new TedgeInfo*[N];
        for (int i = 0; i < N; i++) {
            edgeInfo[i] = new TedgeInfo[N];
            for (int j = 0; j < N; j++) edgeInfo[i][j] = 0;
        }
    }

    void setNodeInfo(int i, TnodeInfo info) {
        nodeInfo[i] = info;
    }

    TnodeInfo getNodeInfo(int i) {
        return nodeInfo[i];
    }

    void addEdge(int i, int j) {
        A[i][j] = 1;  // directional edge
    }

    bool hasEdge(int i, int j) {
        return A[i][j] != 0;
    }

    void markEdgeUsed(int i, int j) {
        edgeInfo[i][j] = 1;
    }

    bool isEdgeUsed(int i, int j) {
        return edgeInfo[i][j] != 0;
    }

    ~Graph() {
        for (int i = 0; i < N; i++) {
            delete[] A[i];
            delete[] edgeInfo[i];
        }
        delete[] A;
        delete[] edgeInfo;
        delete[] nodeInfo;
    }
};

#endif //GRAPH_H
