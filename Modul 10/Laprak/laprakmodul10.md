# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA)</h1>
<p align="center">Annisa Berliana Nindya Syah Putri - 109082500166</p>

## Dasar Teori
Pada modul sebelumnya kita sudah mempelajari struktur data linear seperti list, stack, dan queue, yaitu data yang tersusun berurutan satu demi satu. Modul ini membahas struktur data non-linear yang disebut tree (pohon). Tree dapat dibayangkan sebagai graf tak berarah yang saling terhubung dan tidak memiliki sirkuit (siklus) [1]. Karena bentuknya bercabang, pengolahan tree paling mudah dilakukan dengan fungsi rekursif, sehingga kedua topik ini dipelajari bersamaan.

### A. Fungsi Rekursif
Rekursif adalah proses yang mengulang dirinya sendiri, yaitu sebuah subprogram yang memanggil dirinya sendiri selama kondisi tertentu masih terpenuhi. Konsep ini berkaitan dengan induksi matematika [1]. Sebagai contoh, perpangkatan dua dapat dinyatakan sebagai 2^0 = 1 dan 2^n = 2 * 2^(n-1). Jika dijalankan untuk x = 4, pemanggilan `pangkat_2(4)` akan terurai menjadi 2 * 2 * 2 * 2 * 1 sehingga hasilnya 16 [1].

Syarat sebuah subprogram rekursif adalah sebagai berikut [1].
1. Memiliki kondisi khusus (base case) yang membuat pemanggilan berhenti.
2. Memanggil dirinya sendiri dengan parameter yang berubah apabila kondisi khusus belum terpenuhi.

Kelebihan rekursif adalah penulisan program menjadi lebih singkat dan mudah dipahami. Di sisi lain, rekursif membutuhkan memori tambahan untuk menyimpan activation record serta variabel lokal pada setiap pemanggilan, dan waktu eksekusinya juga lebih lama [1]. Oleh sebab itu, rekursif sebaiknya dipakai ketika penyelesaian iteratif sulit dibuat, efisiensinya masih memadai, atau kejelasan logika lebih penting daripada kecepatan [1].

### B. Pengertian dan Istilah pada Tree
Sebuah tree T memiliki ciri sebagai berikut [1].
1. Tree bisa kosong (empty tree).
2. Hanya ada satu node yang tidak memiliki pendahulu, yaitu akar (root).
3. Setiap node selain root hanya memiliki satu pendahulu.

Istilah-istilah penting pada tree yang dijelaskan di modul adalah [1]:
1. Parent dan child: Node di atas disebut orang tua (parent) dari node di bawahnya yang disebut anak (child)
2. Path (lintasan): Urutan node dari satu node ke node lain, panjang lintasan adalah banyaknya garis penghubung
3. Sibling: Node-node yang memiliki parent yang sama
4. Degree: Jumlah anak dari suatu node, sedangkan degree tree adalah degree terbesar di antara semua node
5. Leaf (daun): Node yang tidak punya anak (degree 0)
6. Internal node: Node yang memiliki anak
7. Height / depth: Jumlah maksimum node pada satu cabang tree |

### C. Jenis-Jenis Tree
1. Ordered tree: Tree yang urutan anak-anaknya diperhitungkan [1].
2. Binary tree: Tree yang setiap node-nya paling banyak memiliki dua anak (left child dan right child). Pada level ke-r, jumlah node maksimum yang mungkin adalah 2^r [1]. Beberapa jenis binary tree yaitu:
   - *Complete binary tree*: setiap level terisi penuh, kecuali mungkin level terakhir. Jika sebuah node berada di indeks K, maka left child berada di indeks 2K, right child di 2K + 1, dan parent di indeks K/2 yang dibulatkan ke bawah [1].
   - *Extended binary tree (2-tree)*: setiap node memiliki tepat 0 atau 2 anak [1].
   - *Binary Search Tree (BST)*: binary tree yang terurut, yaitu semua node di subtree kiri bernilai lebih kecil dari parent-nya dan semua node di subtree kanan bernilai lebih besar [1].
   - *AVL tree*: BST yang selisih tinggi subtree kiri dan kanannya paling besar 1 [1].
   - *Heap tree*: complete binary tree yang nilai parent-nya selalu lebih kecil dari kedua anaknya (min heap) atau selalu lebih besar dari kedua anaknya (max heap) [1].

### D. Operasi pada Binary Search Tree
1. Insert: nilai baru dibandingkan dengan node yang sedang ditunjuk. Jika lebih kecil maka masuk ke subtree kiri, jika lebih besar maka masuk ke subtree kanan, dan diulang sampai ditemukan tempat yang kosong [1].
2. Update: jika setelah diubah posisi node tidak lagi memenuhi aturan BST, tree harus disusun ulang (regenerasi) agar tetap berupa BST [1].
3. Search: pencarian dimulai dari root. Jika nilai yang dicari lebih kecil, pointer pindah ke anak kiri. Jika lebih besar, pindah ke anak kanan. Proses berhenti ketika nilai ditemukan atau pointer sudah menunjuk NULL [1].
4. Delete: ada tiga kemungkinan. Node leaf langsung dihapus tanpa perubahan lain. Node dengan satu anak digantikan oleh anaknya tersebut. Node dengan dua anak digantikan oleh nilai terbesar di subtree kiri atau nilai terkecil di subtree kanan [1].
5. Most-left dan most-right: most-left adalah node paling kiri yang bernilai terkecil, ditemukan dengan terus mengikuti anak kiri dari root. Most-right adalah node paling kanan yang bernilai terbesar, ditemukan dengan terus mengikuti anak kanan [1].

### E. Traversal pada Binary Tree
Traversal adalah cara mengunjungi seluruh node pada tree. Misalkan R adalah root, T1 subtree kiri, dan T2 subtree kanan, maka terdapat tiga urutan kunjungan [1].
- Pre-order: R, T1, T2 (root dikunjungi lebih dulu).
- In-order: T1, R, T2 (root di tengah). Pada BST, hasil in-order selalu terurut dari kecil ke besar.
- Post-order: T1, T2, R (root dikunjungi terakhir).

Pada contoh Gambar 10-13 di modul, hasilnya adalah pre-order 1-2-5-10-7-4-8-9, in-order 10-5-2-7-1-8-4-9, dan post-order 10-5-7-2-8-9-4-1 [1].

### F. ADT Tree dengan Linked List
Pada modul, tree direpresentasikan memakai linked list dengan setiap node (`struct Node`) menyimpan `info` serta pointer `left` dan `right`. Operasi dasar (primitif) yang disediakan antara lain `EmptyTree`, `CreateTree`, `alokasi`, `Dealokasi`, `createElemen`, pencarian elemen (`findElmBinTree`), `InsertBinTree`, `DelBinTree`, `akar`, serta tiga traversal yaitu `PreOrder`, `InOrder`, dan `PostOrder` [1].

## Guided
### 1. Rekrusif
### a. rekrusif.h
```C++
#ifndef REKRUSIF_H
#define REKRUSIF_H

//Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

### b. rekrusif.cpp
```C++
#include "rekrusif.h"

//Implementasi fungsi rekursif pangkat 2
int pangkat_2(int x) {
    //Kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }
    //Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```

### c. main.cpp
```C++
#include <iostream>
#include "rekrusif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```

### Penjelasan Program
Program ini menghitung 2 pangkat x dengan fungsi rekursif. File `rekursif.h` berisi deklarasi fungsi, `rekursif.cpp` berisi isi fungsinya, dan `main.cpp` adalah program utamanya. Di dalam fungsi `pangkat_2`, jika x sama dengan 0 maka fungsi langsung mengembalikan 1 (base case). Jika tidak, fungsi mengembalikan 2 dikali hasil `pangkat_2(x - 1)`, sehingga pemanggilan terus berkurang satu per satu sampai menyentuh base case. Pada `main`, pengguna memasukkan nilai x lalu program menolak nilai negatif. Untuk x = 4 hasil yang tampil adalah 2^4 = 16.

### 2. Binary Search Tree
### a. bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### b. bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false;
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

### c. main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;    
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

### Penjelasan Program
Program ini membuat Binary Search Tree dari linked list. Setiap node menyimpan sebuah angka dan dua pointer, yaitu `left` dan `right`. Program dibagi menjadi `bst.h` (deklarasi), `bst.cpp` (isi fungsi), dan `main.cpp` yang berupa menu berulang sampai pengguna memilih 0. Fungsi `insertNode` membandingkan angka baru dengan node saat ini lalu menaruhnya ke kiri jika lebih kecil atau ke kanan jika lebih besar. Fungsi `searchByData` mencari angka dan jika ketemu akan menampilkan parent, sibling, serta anak kiri dan kanan dari node tersebut. Fungsi `deleteNode` menangani tiga keadaan, yaitu node leaf, node dengan satu anak, dan node dengan dua anak yang digantikan oleh `mostLeft` dari subtree kanan. Fungsi lain seperti `preOrder`, `inOrder`, `postOrder`, `size`, `height`, `mostRight`, `mostLeft`, dan `deleteTree` dipakai untuk menampilkan serta mengelola isi tree dari menu.

## Unguided
### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file
“bstree.h”:
```text
Type infotype: integer
Type address : pointer to Node
Type Node: <
    info : infotype
    left, right : address
>
    function alokasi( x : infotype ) → address procedure insertNode( input/output root : address, 
    input x : infotype )
    function findNode( x : infotype, root : address )→address procedure printInorder( input root : address )
```

Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil 
implementasi ADT pada file “main.cpp”
```text
#include <iostream>
#include "bstree.h"

using namespace std;
int main() {

    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    InOrder(root);
    return 0;
}
```

### a. bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

### b. bstree.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address baru = new Node;
    baru->info = x;
    baru->left = Nil;
    baru->right = Nil;

    return baru;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    while (root != Nil) {
        if (root->info == x) {
            return root;
        } else if (x < root->info) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return Nil;
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;

    address root = Nil;

    int data[] = {1, 2, 6, 4, 5, 3, 6, 7};
    int n = sizeof(data) / sizeof(data[0]);

    for (int i = 0; i < n; i++) {
        insertNode(root, data[i]);
    }

    printInorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 1 :
![Screenshot Output Unguided 1](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2010/Unguided/Unguided%201/Screenshot%202026-12-10%20002727.png)

### Penjelasan Program
Program ini membentuk ADT Binary Search Tree dengan tiga file, yaitu `bstree.h` untuk tipe data dan deklarasi, `bstree.cpp` untuk isi fungsi, dan `main.cpp` untuk pengujian. Fungsi `alokasi` membuat node baru dengan kedua anaknya bernilai Nil. Fungsi `insertNode` bekerja rekursif: jika posisi kosong maka node baru dipasang, jika nilainya sama dengan node saat ini maka diabaikan (agar tidak ada data kembar), dan selain itu angka diteruskan ke subtree kiri atau kanan sesuai besarnya. Fungsi `findNode` mencari angka secara berulang (iteratif) dan mengembalikan alamat node, atau Nil jika tidak ada. Fungsi `printInorder` menampilkan isi tree dari kiri, tengah, lalu kanan. Pada `main`, data 1, 2, 6, 4, 5, 3, 6, 7 dimasukkan dengan sebuah array dan perulangan. Angka 6 yang kedua tidak masuk karena sudah ada, sehingga hasil in-order yang tampil terurut yaitu 1 - 2 - 3 - 4 - 5 - 6 - 7 -.

### 2.
Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut.
➢ fungsi hitungJumlahNode( root:address ) : integer
/* fungsi mengembalikan integer banyak node yang ada di dalam BST*/
➢ fungsi hitungTotalInfo( root:address, start:integer ) : integer
/* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/
➢ fungsi hitungKedalaman( root:address, start:integer ) : integer
/* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */

```text
int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    InOrder(root);
    cout<<"\n";
    cout<<"kedalaman : "<<hitungKedalaman(root,0)<<endl;
    cout<<"jumlah Node : "<<hitungNode(root)<<endl;
    cout<<"total : "<<hitungTotal(root)<<endl;
    return 0;
}
```

### a. bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```

### b. bstree.cpp
```C++
#include <iostream>
#include <algorithm>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address baru = new Node;
    baru->info = x;
    baru->left = Nil;
    baru->right = Nil;

    return baru;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    while (root != Nil) {
        if (root->info == x) {
            return root;
        } else if (x < root->info) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return Nil;
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }

    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }

    start = hitungTotalInfo(root->left, start + root->info);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }

    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);

    return max(kiri, kanan);
}
```

### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;

    address root = Nil;
    int data[] = {1, 2, 6, 4, 5, 3, 6, 7};
    int n = sizeof(data) / sizeof(data[0]);

    for (int i = 0; i < n; i++) {
        insertNode(root, data[i]);
    }

    printInorder(root);
    cout << endl;

    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```

### Output Unguided 2 :
![Screenshot Output Unguided 2](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2010/Unguided/Unguided%202/Screenshot%202026-12-10%20003129.png)

### Penjelasan Program
Pada latihan ini ADT dari latihan 1 ditambah tiga fungsi rekursif. Fungsi `hitungJumlahNode` mengembalikan 0 untuk tree kosong, dan selain itu menjumlahkan banyak node kiri, banyak node kanan, ditambah 1 untuk node saat ini. Fungsi `hitungTotalInfo` menjumlahkan semua nilai node dengan membawa hasil sementara (`start`) dari subtree kiri ke subtree kanan, lalu mengembalikannya ketika sudah mencapai Nil. Fungsi `hitungKedalaman` menaikkan `start` satu tingkat setiap turun ke anak, kemudian mengambil nilai terbesar antara cabang kiri dan kanan memakai `max`. Tree yang terbentuk berbentuk 1 -> 2 -> 6, lalu 6 memiliki anak kiri 4 (yang punya anak 3 dan 5) dan anak kanan 7. Cabang terpanjangnya adalah 1, 2, 6, 4, 5 sehingga kedalaman 5. Jumlah node ada 7 dan totalnya 1+2+3+4+5+6+7 = 28.

### 3. Menampilkan tree secara pre-order dan post-order
### a. bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

void printPreorder(address root);
void printPostorder(address root);

#endif
```

### b. bstree.cpp
```C++
#include <iostream>
#include <algorithm>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address baru = new Node;
    baru->info = x;
    baru->left = Nil;
    baru->right = Nil;

    return baru;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    while (root != Nil) {
        if (root->info == x) {
            return root;
        } else if (x < root->info) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return Nil;
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }

    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }

    start = hitungTotalInfo(root->left, start + root->info);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }

    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);

    return max(kiri, kanan);
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

### c. main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    int data[] = {6, 4, 7, 2, 5, 1, 3};
    int n = sizeof(data) / sizeof(data[0]);

    for (int i = 0; i < n; i++) {
        insertNode(root, data[i]);
    }

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 3 :
![Screenshot Output Unguided 3](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2010/Unguided/Unguided%203/Screenshot%202026-12-10%20003451.png)

### Penjelasan Program
Latihan ini menambahkan dua traversal rekursif pada ADT sebelumnya. Fungsi `printPreorder` mencetak node saat ini terlebih dahulu, kemudian menelusuri subtree kiri dan kanan. Sebaliknya, `printPostorder` menelusuri subtree kiri dan kanan lebih dulu, baru mencetak node saat ini. Pada `main`, angka 6, 4, 7, 2, 5, 1, 3 dimasukkan sehingga terbentuk tree seperti Gambar 10-18, yaitu 6 sebagai root dengan anak 4 dan 7, lalu 4 memiliki anak 2 dan 5, dan 2 memiliki anak 1 dan 3. Hasilnya pre-order 6 - 4 - 2 - 1 - 3 - 5 - 7 - dan post-order 1 - 3 - 2 - 5 - 4 - 7 - 6 -.

## Kesimpulan
Dari praktikum Modul 10 dapat disimpulkan bahwa rekursif sangat cocok untuk masalah yang langkah penyelesaiannya berulang dan berpola, asalkan ada base case supaya pemanggilan tidak berjalan terus. Tree sebagai struktur data non-linear bisa direpresentasikan dengan linked list, dan pada Binary Search Tree aturan "kecil ke kiri, besar ke kanan" membuat proses insert, search, delete, serta pencarian most-left dan most-right menjadi lebih terarah. Pada latihan, rekursi dipakai untuk menghitung jumlah node, total nilai, dan kedalaman tree, serta untuk melakukan traversal in-order, pre-order, dan post-order. In-order menghasilkan data terurut naik, pre-order mendahulukan root, dan post-order menempatkan root di akhir. Secara keseluruhan, praktikum ini menunjukkan bahwa tree dan rekursif saling melengkapi karena bentuk tree yang bercabang sangat mudah ditelusuri dengan pemanggilan fungsi ke dirinya sendiri.

## Referensi
[1] Informatics Laboratory, Fakultas Informatika, Telkom University. (t.t.). Modul 10: TREE (BAGIAN PERTAMA). Modul Praktikum Struktur Data.
