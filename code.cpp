#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
using namespace std;
// txn - transaction number, type - read or write, item - which data is being accessed
struct input {
    int txn; 
    int time;
    char type; 
    char item;
};
// detect cycle in directed graph
bool hasCycle(int node, const map<int, set<int>>& graph, set<int>& visited, set<int>& st) {
    visited.insert(node);
    st.insert(node);
    if (graph.find(node) != graph.end()) {
        for (int neighbor : graph.at(node)) {
            if (st.find(neighbor) != st.end()) {
                return true;
            }
            if (visited.find(neighbor) == visited.end()) {
                if (hasCycle(neighbor, graph, visited, st)) {
                    return true;
                }
            }
        }
    }
    st.erase(node);
    return false;
}

bool check(const vector<input>& ops) {
    map<int, set<int>> graph;
    for (int i = 0; i < ops.size(); i++) {
        for (int j = i + 1; j < ops.size(); j++) {
            if (ops[i].txn != ops[j].txn && ops[i].item == ops[j].item) {
                if (ops[i].type == 'W' || ops[j].type == 'W') {
                    graph[ops[i].txn].insert(ops[j].txn);
                }
            }
        }
    }
    set<int> visited;
    for (const auto& pair : graph) {
        if (visited.find(pair.first) == visited.end()) {
            set<int> st;
            if (hasCycle(pair.first, graph, visited, st)) {
                return false;
            }
        }
    }
    
    return true;
}

int main() {
    vector<input> ops;
    string line;
    int currentTxn = 0;
    
    while (getline(cin, line)) {
        if (line.empty()) continue;
        
        if (line[0] == 'T') {
            currentTxn++;
            continue;
        }
        stringstream ss(line);
        string operation; 
        
        while (ss >> operation) {
            int pos = operation.find(',');
            if (pos == string::npos) continue;
            
            int time = stoi(operation.substr(0, pos));
            string opStr = operation.substr(pos + 1);
            
            input op;
            op.time = time;
            op.txn = currentTxn;
            
            if (opStr.find("READ") != string::npos) {
                op.type = 'R';
                int start = opStr.find('(');
                op.item = opStr[start + 1];
            } else if (opStr.find("WRITE") != string::npos) {
                op.type = 'W';
                int start = opStr.find('(');
                op.item = opStr[start + 1];
            }
            
            ops.push_back(op);
        }
    }
    
    sort(ops.begin(), ops.end(), [](const input& a, const input& b) {
        return a.time < b.time;
    });
    
    cout << (check(ops) ? 1 : 0) << endl;
    
    return 0;
}