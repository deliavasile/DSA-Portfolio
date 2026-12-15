#include <iostream>
#include <fstream>
#include "heap.h"
using namespace std;

#define MAX_TASKS 5
#define MAX_CORES 10

struct Task {
    int id;
    float workload, deadline;
};

struct Core {
    float speed, power;
};

struct State { //partial schedule
    int taskIndex; //how many tasks are assigned
    int assignment[MAX_TASKS]; //core assigned to task i
    float startTimes[MAX_TASKS]; //when i starts and ends
    float endTimes[MAX_TASKS];
    float totalEnergy;

    bool operator<(const State& other) const { //for heap.h
        return totalEnergy > other.totalEnergy;
    }

    bool operator>(const State& other) const {
        return totalEnergy < other.totalEnergy;
    }
};

int getTaskIndex(Task tasks[], int N, int id) {
    for (int i = 0; i < N; i++)
        if (tasks[i].id == id)
            return i;
    return -1;
}

bool dfsCycle(int node, int N, int adj[MAX_TASKS][MAX_TASKS], bool visited[], bool recStack[], bool inCycle[]) { //marks tasks involved in dependency cycles
    visited[node] = true;
    recStack[node] = true;
    for (int i = 0; i < N; i++) {
        if (adj[node][i]) {
            if (!visited[i] && dfsCycle(i, N, adj, visited, recStack, inCycle)) {
                inCycle[node] = true;
                return true;
            } else if (recStack[i]) {
                inCycle[node] = true;
                return true;
            }
        }
    }
    recStack[node] = false;
    return false;
}

void topologicalSortUtil(int node, int N, int adj[MAX_TASKS][MAX_TASKS], bool visited[], bool inCycle[], int sorted[], int &index) { //order of tasks
    visited[node] = true;
    for (int i = 0; i < N; i++) {
        if (adj[node][i] && !visited[i] && !(inCycle[node] && inCycle[i])) {
            topologicalSortUtil(i, N, adj, visited, inCycle, sorted, index);
        }
    }
    sorted[index--] = node;
}

void topologicalSort(int N, int adj[MAX_TASKS][MAX_TASKS], bool inCycle[], int sorted[]) {
    bool visited[MAX_TASKS] = {false};
    int index = N - 1;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            topologicalSortUtil(i, N, adj, visited, inCycle, sorted, index);
        }
    }
}

int main() {
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "ERROR: Could not open input.txt\n";
        return 1;
    }

    int N;
    fin >> N;
    Task tasks[MAX_TASKS];
    for (int i = 0; i < N; i++)
        fin >> tasks[i].id >> tasks[i].workload >> tasks[i].deadline;

    int M;
    fin >> M;
    int fromIds[MAX_TASKS], toIds[MAX_TASKS];
    for (int i = 0; i < M; i++)
        fin >> fromIds[i] >> toIds[i];

    int adj[MAX_TASKS][MAX_TASKS] = {0};
    for (int i = 0; i < M; i++) {
        int fromIdx = getTaskIndex(tasks, N, fromIds[i]);
        int toIdx = getTaskIndex(tasks, N, toIds[i]);
        if (fromIdx != -1 && toIdx != -1)
            adj[fromIdx][toIdx] = 1;
    }

    bool inCycle[MAX_TASKS] = {false};
    bool visited[MAX_TASKS] = {false};
    bool recStack[MAX_TASKS] = {false};
    for (int i = 0; i < N; i++)
        if (!visited[i]) dfsCycle(i, N, adj, visited, recStack, inCycle);

    int K;
    fin >> K;
    Core cores[MAX_CORES];
    for (int i = 0; i < K; i++)
        fin >> cores[i].speed >> cores[i].power;

    int order[MAX_TASKS];
    topologicalSort(N, adj, inCycle, order);

    Heap<State> heap(10000); //a heap to store partial schedule
    for (int c = 0; c < K; ++c) {
        float dur = tasks[order[0]].workload / cores[c].speed;
        float end = dur;
        if (end <= tasks[order[0]].deadline) {
            State s;
            s.taskIndex = 1;
            for (int i = 0; i < MAX_TASKS; i++) s.assignment[i] = -1;
            s.assignment[order[0]] = c;
            for (int i = 0; i < MAX_TASKS; i++) s.startTimes[i] = s.endTimes[i] = 0;
            s.startTimes[order[0]] = 0;
            s.endTimes[order[0]] = end;
            s.totalEnergy = dur * cores[c].power;
            heap.insertElement(s);
        }
    }

    float bestEnergy = 1e9;
    State bestState;

    while (heap.currentDim >= 0) { //keeps extracting the best partial schedule
        State s = heap.deleteElement();
        if (s.taskIndex == N) {
            if (s.totalEnergy < bestEnergy) {
                bestEnergy = s.totalEnergy;
                bestState = s;
            }
            continue;
        }
        int i = order[s.taskIndex];
        for (int c = 0; c < K; ++c) {
            float depsEnd = 0;
            for (int j = 0; j < N; ++j) {
                if (adj[j][i] && !(inCycle[i] && inCycle[j]) && s.endTimes[j] > depsEnd)
                    depsEnd = s.endTimes[j];
            }
            float coreFree = 0;
            for (int j = 0; j < N; ++j)
                if (s.assignment[j] == c && s.endTimes[j] > coreFree)
                    coreFree = s.endTimes[j];
            float start = (depsEnd > coreFree) ? depsEnd : coreFree;
            float dur = tasks[i].workload / cores[c].speed;
            float end = start + dur;
            if (end > tasks[i].deadline) continue;

            State ns = s;
            ns.assignment[i] = c;
            ns.startTimes[i] = start;
            ns.endTimes[i] = end;
            ns.totalEnergy += dur * cores[c].power;
            ns.taskIndex++;
            heap.insertElement(ns);
        }
    }

    if (bestEnergy == 1e9) {
        cout << "Scheduling failed. No solution found that meets all deadlines.\n";
        return 0;
    }

    cout << "--- Scheduling Results ---\n";
    printf("Minimum Total Energy Consumed: %.2f\n", bestEnergy);
    cout << "Schedule (one optimal):\n";
    cout << "Task | Core | Start | End  | Energy\n";
    cout << "-----|------|-------|------|--------\n";

    for (int i = 0; i < N; i++) {
        int tid = tasks[i].id;
        int c = bestState.assignment[i];
        float start = bestState.startTimes[i];
        float end = bestState.endTimes[i];
        float dur = end - start;
        float energy = dur * cores[c].power;
        printf("  %d  |  %d   | %.2f  | %.2f | %.2f\n", tid, c, start, end, energy);
    }

    return 0;
}
