#include "graph.h"
using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    const char simpul[] = "ABCDEFGH";
    for (int i = 0; simpul[i] != '\0'; i++) {
        InsertNode(G, simpul[i]);
    }

    const char sisi[][3] = {"AB", "AC", "BD", "BE", "CF",
                            "CG", "DH", "EH", "FH", "GH"};
    for (const auto &s : sisi) {
        ConnectNode(FindNode(G, s[0]), FindNode(G, s[1]));
    }

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    cout << endl;
    cout << "=== HASIL PENELUSURAN DFS ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    cout << endl;
    cout << "=== HASIL PENELUSURAN BFS ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}