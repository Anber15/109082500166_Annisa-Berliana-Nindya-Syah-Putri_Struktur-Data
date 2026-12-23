# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH </h1>
<p align="center">Annisa Berliana Nindya Syah Putri - 109082500166</p>

## Dasar Teori
### A. Konsep Graph<br/>
Graph adalah struktur data untuk menggambarkan sekumpulan objek beserta hubungan di antaranya. Objek disebut node atau vertex, sedangkan hubungannya disebut edge, dan himpunan node pada graph tidak boleh kosong. Contohnya, tempat kost dan Common Lab dapat dianggap sebagai dua node, lalu jalan yang menghubungkannya sebagai edge. Dua node dikatakan bertetangga jika dihubungkan langsung oleh sebuah edge.

### B. Struktur dan Komponen Utama
Graph pada praktikum ini direpresentasikan dengan multilist karena sifatnya dinamis. List induk berisi node-node graph, dan setiap node induk memiliki list anak yang mencatat node tujuan dari edge-nya. Setiap ElmNode terdiri dari info, visited, firstEdge, dan Next, sedangkan ElmEdge terdiri dari Node dan Next. Struktur Graph sendiri menyimpan first, yaitu penunjuk ke node pertama. Selain multilist, graph juga dapat direpresentasikan dengan array dua dimensi berukuran n x n, yaitu angka 1 berarti bertetangga dan 0 berarti tidak.

### C. Jenis-Jenis Graph
Berdasarkan arah edge-nya, graph dibagi menjadi dua. Edge juga dapat diberi nilai, misalnya jarak antarkota atau biaya transportasi.
1. Graph Berarah: Hubungan hanya berlaku sesuai arah panah, sehingga A yang terhubung ke B belum tentu berlaku sebaliknya.
2. Graph Tidak Berarah: Satu edge menghubungkan kedua node secara timbal balik.

### Penelusuran Graph
Penelusuran adalah proses mengunjungi node dengan urutan tertentu. Status visited dipakai agar satu node tidak ditampilkan lebih dari sekali.
1. Breadth First Search (BFS): Node awal dikunjungi lebih dulu, lalu semua node pada kedalaman berikutnya dari kiri ke kanan, dengan bantuan queue.
2. Depth First Search (DFS): Penelusuran diteruskan ke satu cabang sampai habis sebelum pindah ke cabang lain, dengan bantuan stack.
3. Topological Sort: Menyusun elemen pada graph berarah yang terurut sebagian menjadi urutan linear, dengan cara berulang kali mengambil elemen tanpa predecessor. Hasil urutannya bisa lebih dari satu kemungkinan.

## Guided
### Guided 1
#### 1. Graph
##### Code Program
###### a. graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

###### b. graph.cpp
```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

void CreateGraph(Graph &G)
{
    G.First = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge;
        node1->firstEdge = Edge1;

        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        {
            if (PrevE == NULL)
            {
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

void DeleteNode(Graph &G, infoGraph X)
{
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus);
        nodeLainnya = nodeLainnya->Next;
    }

    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    if (G.First == nodeHapus)
    {
        G.First = nodeHapus->Next;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    delete nodeHapus;
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

###### c. main.cpp
```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

##### Penjelasan Program
Program ini membangun graph tidak berarah berisi enam node (A sampai F) dan delapan edge. File `graph.h` berisi tipe data node, edge, dan graph beserta deklarasi operasinya. Pada `graph.cpp`, InsertNode menambahkan node di bagian belakang list induk, sedangkan ConnectNode membuat edge pada kedua node dengan cara insert first, sehingga tetangga yang terakhir dihubungkan tampil paling awal. DeleteNode memutus semua edge yang mengarah ke node target, menghapus edge miliknya, melepaskannya dari list induk, lalu membebaskan memorinya. PrintBFS memakai queue dan menandai node saat masuk antrean, sedangkan PrintDFS memakai stack dan menandai node saat dikeluarkan. Pada `main.cpp`, graph ditampilkan dan ditelusuri dari node A, kemudian node E dihapus dan graph ditelusuri kembali untuk melihat perubahannya.

## Unguided
### Unguided 1
#### Buatlah ADT Graph tidak berarah file "graph.h":
```text
Type infoGraph: char 
Type adrNode : pointer to ElmNode 
Type adrEdge : pointer to ElmNode 
Type ElmNode  < 
    info : infoGraph 
    visited : integer 
    firstEdge : adrEdge 
    Next : adrNode 
> 
Type ElmEdge  < 
    Node : adrNode 
    Next : adrEdge 
> 
Type Graph  < 
    first : adrNode 
> 
procedure CreateGraph (input/output G : Graph) 
procedure InsertNode (input/output G : Graph,  input X : infotype) 
procedure ConnectNode (input/output N1, N2 : adrNode) 
procedure PrintInfoGraph (input G : Graph)
```
Buatlah implementasi ADT Graph pada file "graph.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp" (Gambar 14-14 Ilustrasi Graph).

##### a. graph.h
###### Code Program
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void TambahEdge(adrNode asal, adrNode tujuan);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif
```

##### b. graph.cpp
###### Code Program
```C++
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
```

##### c. main.cpp
###### Code Program
```C++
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

    return 0;
}
```

##### Output Unguided 1
![Screenshot Output Unguided 1](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2014/Unguided/Unguided%201/Screenshot%202026-12-23%20205947.png)

##### Penjelasan Program
File `graph.h` berisi struktur data ElmNode, ElmEdge, dan Graph sesuai spesifikasi soal beserta deklarasi prosedurnya. Pada `graph.cpp`, CreateGraph mengosongkan graph, sedangkan InsertNode menambahkan node di ujung list induk memakai pointer ke pointer (`posisi`). ConnectNode memanggil TambahEdge dua kali karena graph tidak berarah, lalu PrintInfoGraph menampilkan setiap node beserta tetangganya. Pada `main.cpp`, node A sampai H dibuat dari sebuah string dan sepuluh edge pada Gambar 14-14 dihubungkan dari array pasangan.

### Unguided 2
#### Buatlah prosedur untuk menampilkan hasil penelusuran DFS.
#### prosedur PrintDFS (Graph G, adrNode N);

##### a. graph.h
###### Code Program
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
#include <stack>

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void TambahEdge(adrNode asal, adrNode tujuan);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);

#endif
```

##### b. graph.cpp
###### Code Program
```C++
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

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != nullptr; P = P->Next) {
        P->visited = 0;
    }
}

void PushTerbalik(stack<adrNode> &S, adrEdge E) {
    if (E == nullptr) {
        return;
    }
    PushTerbalik(S, E->Next);
    if (E->Node->visited == 0) {
        S.push(E->Node);
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == nullptr) {
        return;
    }
    ResetVisited(G);
    stack<adrNode> S;
    S.push(N);

    while (!S.empty()) {
        adrNode X = S.top();
        S.pop();
        if (X->visited == 0) {
            X->visited = 1;
            cout << X->info << " ";
            PushTerbalik(S, X->firstEdge);
        }
    }
    cout << endl;
}
```

##### c. main.cpp
###### Code Program
```C++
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

    return 0;
}
```

##### Output Unguided 2
![Screenshot Output Unguided 2](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2014/Unguided/Unguided%202/Screenshot%202026-12-23%20210327.png)

##### Penjelasan Program
Program ini melanjutkan ADT pada Unguided 1 dengan menambahkan ResetVisited dan PrintDFS. ResetVisited mengembalikan penanda semua node menjadi 0. PrintDFS memakai stack sesuai algoritma pada modul, dan PushTerbalik memasukkan tetangga mulai dari yang paling belakang agar tetangga pertama dikunjungi lebih dulu. Penelusuran dari node A menghasilkan urutan A B D H E F C G.

### Unguided 3
#### Buatlah prosedur untuk menampilkan hasil penelusuran BFS.
#### prosedur PrintBFS (Graph G, adrNode N);

##### a. graph.h
###### Code Program
```C++
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
#include <queue>
#include <stack>

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph X);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void TambahEdge(adrNode asal, adrNode tujuan);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

##### b. graph.cpp
###### Code Program
```C++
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

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != nullptr; P = P->Next) {
        P->visited = 0;
    }
}

void PushTerbalik(stack<adrNode> &S, adrEdge E) {
    if (E == nullptr) {
        return;
    }
    PushTerbalik(S, E->Next);
    if (E->Node->visited == 0) {
        S.push(E->Node);
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == nullptr) {
        return;
    }
    ResetVisited(G);
    stack<adrNode> S;
    S.push(N);

    while (!S.empty()) {
        adrNode X = S.top();
        S.pop();
        if (X->visited == 0) {
            X->visited = 1;
            cout << X->info << " ";
            PushTerbalik(S, X->firstEdge);
        }
    }
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == nullptr) {
        return;
    }
    ResetVisited(G);
    queue<adrNode> Q;
    Q.push(N);

    while (!Q.empty()) {
        adrNode X = Q.front();
        Q.pop();
        if (X->visited == 0) {
            X->visited = 1;
            cout << X->info << " ";
            for (adrEdge E = X->firstEdge; E != nullptr; E = E->Next) {
                if (E->Node->visited == 0) {
                    Q.push(E->Node);
                }
            }
        }
    }
    cout << endl;
}
```

##### c. main.cpp
###### Code Program
```C++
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
```

##### Output Unguided 3
![Screenshot Output Unguided 3](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2014/Unguided/Unguided%203/Screenshot%202026-12-23%20210535.png)

##### Penjelasan Program
Program ini menambahkan PrintBFS pada program Unguided 2. PrintBFS memakai queue, sehingga node yang lebih dekat dengan node awal diproses lebih dulu. Node ditandai dan dicetak saat keluar dari antrean, sehingga node yang sempat masuk antrean lebih dari sekali tetap hanya dicetak sekali. Penelusuran dari node A menghasilkan urutan A B C D E F G H.

## Kesimpulan
Berdasarkan praktikum yang telah dilakukan, dapat disimpulkan bahwa graph tidak berarah dapat diimplementasikan dengan multilist berbasis pointer. Melalui program ini, node dan edge dapat ditambahkan secara dinamis, dengan setiap hubungan dicatat pada kedua node. Penelusuran dari node A menghasilkan urutan A B D H E F C G untuk DFS dan A B C D E F G H untuk BFS. Perbedaan tersebut berasal dari struktur bantu yang dipakai, yaitu stack pada DFS dan queue pada BFS.

## Referensi
Laboratorium Informatika, Fakultas Informatika, Telkom University. (t.t.). Modul 14: Graph. Dalam Modul praktikum struktur data (hlm. 102–111). Telkom University.