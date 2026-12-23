#include "graph.h"
using namespace std;

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AlokasiNode(infoGraph X) {
    return new ElmNode{X, 0, nullptr, nullptr};
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode *posisi = &G.first;
    while (*posisi != nullptr) {
        posisi = &(*posisi)->Next;
    }
    *posisi = AlokasiNode(X);
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr && P->info != X) {
        P = P->Next;
    }
    return P;
}

void TambahEdge(adrNode asal, adrNode tujuan) {
    adrEdge *posisi = &asal->firstEdge;
    while (*posisi != nullptr) {
        posisi = &(*posisi)->Next;
    }
    *posisi = new ElmEdge{tujuan, nullptr};
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) {
        cout << "Node tidak ditemukan!" << endl;
        return;
    }
    TambahEdge(N1, N2);
    TambahEdge(N2, N1);
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != nullptr; P = P->Next) {
        cout << "Node " << P->info << " terhubung ke: ";
        for (adrEdge E = P->firstEdge; E != nullptr; E = E->Next) {
            cout << E->Node->info << " ";
        }
        cout << endl;
    }
}