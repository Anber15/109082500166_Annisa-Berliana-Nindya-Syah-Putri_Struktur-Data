# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST </h1>
<p align="center">Annisa Berliana Nindya Syah Putri - 109082500166</p>

## Dasar Teori
### A. Multi Linked List<br/>
Multi linked list adalah kumpulan beberapa list berbeda yang saling terhubung. Setiap elemennya bisa punya list sendiri, sehingga biasanya ada list yang berperan sebagai induk dan ada yang berperan sebagai anak [1]. Contohnya pada data pegawai, list pegawai menjadi list induk, lalu setiap pegawai menunjuk ke satu list anak miliknya. Jadi di dalamnya ada dua jenis list, yaitu list pegawai dan list anak [1].

### B. Insert<br/>
#### 1. Insert Anak
Sebelum menambahkan elemen anak, elemen induknya harus diketahui dulu [1]. Kalau memakai konsep insert last, langkah pertama adalah mencari posisi induk yang dituju, misalnya pegawai 1. Setelah induknya ketemu, elemen anak yang baru diletakkan di posisi paling akhir pada list anak milik induk tersebut [1].
#### 2. Insert Induk
Cara menambahkan elemen induk sama dengan insert pada singly, doubly, maupun circular linked list [1].

### C. Delete<br/>
#### 1. Delete Anak
Sama seperti insert anak, penghapusan elemen anak juga harus diawali dengan menunjuk induknya supaya posisi anak yang akan dihapus bisa diketahui [1]. Misalnya pada delete last milik pegawai 1, yang hilang hanya anak paling akhir dari pegawai tersebut, sedangkan list anak milik induk lain tidak berubah [1].
#### 2. Delete Induk
Kalau sebuah elemen induk dihapus, semua anak yang dimilikinya juga harus ikut dihapus [1]. Contohnya saat pegawai 1 dihapus, list anaknya ikut hilang dan list induk tinggal berisi pegawai 2 dan pegawai 3 beserta anak-anaknya [1].

## Guided
### 1. Multi Linked List
### a. mll.h
```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

### b. mll.cpp
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

### c. main.cpp
```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```
Program ini memodelkan struktur data Multi Linked List untuk menyimpan menu restoran, di mana list induk berisi kategori makanan dan setiap kategori memiliki list anak berisi data menu berupa id, nama, dan harga, dengan keduanya berbentuk doubly linked list. Cara kerjanya berfokus pada field L_Anak di dalam node parent yang membuat setiap kategori memegang list anaknya sendiri, sehingga operasi insert dan delete (first, last, after) dapat dilakukan pada list induk maupun list anak, di mana penghapusan parent akan memanggil hapusListAnak terlebih dahulu agar seluruh anaknya ikut didealokasi. Selain itu, terdapat fungsi pencarian dan pembaruan data berdasarkan ID serta fungsi print untuk menampilkan isi list, yang seluruhnya diuji pada program utama melalui proses penambahan, pencarian, pembaruan, dan penghapusan data.


## Unguided 
### 1. Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.   
### a. multilist.h
```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak
{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak
{
    address_anak first;
    address_anak last;
};

struct elemen_list_induk
{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk
{
    address first;
    address last;
};

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif
```
### b. multilist.cpp
```C++
#include "multilist.h"

bool ListEmpty(listinduk L)
{
    return (L.first == Nil && L.last == Nil);
}

bool ListEmptyAnak(listanak L)
{
    return (L.first == Nil && L.last == Nil);
}

void CreateList(listinduk &L)
{
    L.first = L.last = Nil;
}

void CreateListAnak(listanak &L)
{
    L.first = L.last = Nil;
}

address alokasi(infotypeinduk P)
{
    address baru = new elemen_list_induk;
    baru->info = P;
    CreateListAnak(baru->lanak);
    baru->prev = baru->next = Nil;
    return baru;
}

address_anak alokasiAnak(infotypeanak P)
{
    address_anak baru = new elemen_list_anak;
    baru->info = P;
    baru->prev = baru->next = Nil;
    return baru;
}

void dealokasiAnak(address_anak P)
{
    delete P;
}

void dealokasi(address P)
{
    address_anak bantu = P->lanak.first;
    while (bantu != Nil)
    {
        address_anak berikut = bantu->next;
        dealokasiAnak(bantu);
        bantu = berikut;
    }
    delete P;
}

address findElm(listinduk L, infotypeinduk X)
{
    address bantu = L.first;
    while (bantu != Nil && bantu->info != X)
    {
        bantu = bantu->next;
    }
    return bantu;
}

address_anak findElm(listanak Lanak, infotypeanak X)
{
    address_anak bantu = Lanak.first;
    while (bantu != Nil && bantu->info != X)
    {
        bantu = bantu->next;
    }
    return bantu;
}

bool fFindElm(listinduk L, address P)
{
    address bantu = L.first;
    while (bantu != Nil && bantu != P)
    {
        bantu = bantu->next;
    }
    return bantu != Nil;
}

bool fFindElmanak(listanak Lanak, address_anak P)
{
    address_anak bantu = Lanak.first;
    while (bantu != Nil && bantu != P)
    {
        bantu = bantu->next;
    }
    return bantu != Nil;
}

address findBefore(listinduk L, address P)
{
    if (!fFindElm(L, P))
    {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P)
{
    if (!fFindElmanak(Lanak, P) || P->info != X)
    {
        return Nil;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P)
{
    P->next = L.first;
    if (ListEmpty(L))
    {
        L.last = P;
    }
    else
    {
        L.first->prev = P;
    }
    L.first = P;
}

void insertLast(listinduk &L, address P)
{
    P->prev = L.last;
    if (ListEmpty(L))
    {
        L.first = P;
    }
    else
    {
        L.last->next = P;
    }
    L.last = P;
}

void insertAfter(listinduk &L, address P, address Prec)
{
    if (Prec == Nil)
    {
        return;
    }
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next == Nil)
    {
        L.last = P;
    }
    else
    {
        Prec->next->prev = P;
    }
    Prec->next = P;
}

void insertFirstAnak(listanak &L, address_anak P)
{
    P->next = L.first;
    if (ListEmptyAnak(L))
    {
        L.last = P;
    }
    else
    {
        L.first->prev = P;
    }
    L.first = P;
}

void insertLastAnak(listanak &L, address_anak P)
{
    P->prev = L.last;
    if (ListEmptyAnak(L))
    {
        L.first = P;
    }
    else
    {
        L.last->next = P;
    }
    L.last = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec)
{
    if (Prec == Nil)
    {
        return;
    }
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next == Nil)
    {
        L.last = P;
    }
    else
    {
        Prec->next->prev = P;
    }
    Prec->next = P;
}

void delFirst(listinduk &L, address &P)
{
    P = L.first;
    if (P == Nil)
    {
        return;
    }
    L.first = P->next;
    if (L.first == Nil)
    {
        L.last = Nil;
    }
    else
    {
        L.first->prev = Nil;
    }
    P->next = Nil;
}

void delLast(listinduk &L, address &P)
{
    P = L.last;
    if (P == Nil)
    {
        return;
    }
    L.last = P->prev;
    if (L.last == Nil)
    {
        L.first = Nil;
    }
    else
    {
        L.last->next = Nil;
    }
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec)
{
    P = (Prec == Nil) ? Nil : Prec->next;
    if (P == Nil)
    {
        return;
    }
    Prec->next = P->next;
    if (P->next == Nil)
    {
        L.last = Prec;
    }
    else
    {
        P->next->prev = Prec;
    }
    P->next = P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X)
{
    address target = findElm(L, X);
    if (target == Nil)
    {
        return;
    }
    address hapus;
    if (target == L.first)
    {
        delFirst(L, hapus);
    }
    else
    {
        delAfter(L, hapus, target->prev);
    }
    dealokasi(hapus);
}

void delFirstAnak(listanak &L, address_anak &P)
{
    P = L.first;
    if (P == Nil)
    {
        return;
    }
    L.first = P->next;
    if (L.first == Nil)
    {
        L.last = Nil;
    }
    else
    {
        L.first->prev = Nil;
    }
    P->next = Nil;
}

void delLastAnak(listanak &L, address_anak &P)
{
    P = L.last;
    if (P == Nil)
    {
        return;
    }
    L.last = P->prev;
    if (L.last == Nil)
    {
        L.first = Nil;
    }
    else
    {
        L.last->next = Nil;
    }
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec)
{
    P = (Prec == Nil) ? Nil : Prec->next;
    if (P == Nil)
    {
        return;
    }
    Prec->next = P->next;
    if (P->next == Nil)
    {
        L.last = Prec;
    }
    else
    {
        P->next->prev = Prec;
    }
    P->next = P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X)
{
    address_anak target = findElm(L, X);
    if (target == Nil)
    {
        return;
    }
    address_anak hapus;
    if (target == L.first)
    {
        delFirstAnak(L, hapus);
    }
    else
    {
        delAfterAnak(L, hapus, target->prev);
    }
    dealokasiAnak(hapus);
}

void printInfoAnak(listanak Lanak)
{
    if (ListEmptyAnak(Lanak))
    {
        cout << "      (tidak ada anak)" << endl;
    }
    for (address_anak a = Lanak.first; a != Nil; a = a->next)
    {
        cout << "      - Anak : " << a->info << endl;
    }
}

void printInfo(listinduk L)
{
    if (ListEmpty(L))
    {
        cout << "  (list induk kosong)" << endl;
    }
    for (address i = L.first; i != Nil; i = i->next)
    {
        cout << "  Induk : " << i->info << endl;
        printInfoAnak(i->lanak);
    }
}

int nbList(listinduk L)
{
    int jumlah = 0;
    for (address i = L.first; i != Nil; i = i->next)
    {
        jumlah++;
    }
    return jumlah;
}

int nbListAnak(listanak Lanak)
{
    int jumlah = 0;
    for (address_anak a = Lanak.first; a != Nil; a = a->next)
    {
        jumlah++;
    }
    return jumlah;
}

void delAll(listinduk &L)
{
    address bantu = L.first;
    while (bantu != Nil)
    {
        address berikut = bantu->next;
        dealokasi(bantu);
        bantu = berikut;
    }
    CreateList(L);
}
```
### c. main.cpp
```C++
#include "multilist.h"

void tambahAnak(listinduk L, int induk, int anak)
{
    insertLastAnak(findElm(L, induk)->lanak, alokasiAnak(anak));
}

string status(bool ada)
{
    return ada ? "ada" : "tidak ada";
}

string hasilCari(address P)
{
    return P != Nil ? "ditemukan" : "tidak ditemukan";
}

void buangAnak(string operasi, address_anak P)
{
    cout << operasi << " : " << P->info << " dihapus" << endl;
    dealokasiAnak(P);
}

void buangInduk(string operasi, address P)
{
    cout << operasi << " : induk " << P->info << " dihapus" << endl;
    dealokasi(P);
}

void judul(string teks)
{
    cout << "\n=== " << teks << " ===" << endl;
}

int main()
{
    listinduk L;
    CreateList(L);

    cout << "=== 1. INSERT INDUK ===" << endl;
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(4));
    insertAfter(L, alokasi(3), findElm(L, 2));
    cout << "Jumlah induk : " << nbList(L) << endl;
    printInfo(L);

    judul("2. INSERT ANAK");
    int anakSatu[] = {11, 12, 13};
    for (int x : anakSatu)
    {
        tambahAnak(L, 1, x);
    }
    address satu = findElm(L, 1);
    insertAfterAnak(satu->lanak, alokasiAnak(14), findElm(satu->lanak, 11));
    tambahAnak(L, 2, 22);
    insertFirstAnak(findElm(L, 2)->lanak, alokasiAnak(21));
    tambahAnak(L, 3, 31);
    tambahAnak(L, 3, 32);
    printInfo(L);

    judul("3. PENCARIAN");
    address tiga = findElm(L, 3);
    cout << "Induk 3 : " << hasilCari(tiga) << ", jumlah anak = " << nbListAnak(tiga->lanak) << endl;
    cout << "Induk 9 : " << hasilCari(findElm(L, 9)) << endl;
    cout << "fFindElm(induk 3) : " << status(fFindElm(L, tiga)) << endl;
    cout << "Induk sebelum induk 3 : " << findBefore(L, tiga)->info << endl;
    address_anak duaBelas = findElm(satu->lanak, 12);
    cout << "fFindElmanak(anak 12 di induk 1) : " << status(fFindElmanak(satu->lanak, duaBelas)) << endl;
    cout << "Anak sebelum anak 12 di induk 1 : " << findBeforeAnak(satu->lanak, 12, duaBelas)->info << endl;

    judul("4. DELETE ANAK (induk 1 dan 2)");
    address_anak lepas;
    delLastAnak(satu->lanak, lepas);
    buangAnak("delLastAnak ", lepas);
    delFirstAnak(satu->lanak, lepas);
    buangAnak("delFirstAnak", lepas);
    delAfterAnak(satu->lanak, lepas, satu->lanak.first);
    buangAnak("delAfterAnak", lepas);
    delPAnak(findElm(L, 2)->lanak, 22);
    cout << "delPAnak     : anak 22 dihapus dari induk 2" << endl;
    printInfo(L);

    judul("5. DELETE INDUK (anak ikut terhapus)");
    address keluar;
    delFirst(L, keluar);
    buangInduk("delFirst", keluar);
    delLast(L, keluar);
    buangInduk("delLast ", keluar);
    delP(L, 3);
    cout << "delP     : induk 3 dihapus" << endl;
    printInfo(L);

    insertLast(L, alokasi(5));
    delAfter(L, keluar, findElm(L, 2));
    cout << "delAfter : induk " << keluar->info << " (setelah induk 2) dihapus" << endl;
    dealokasi(keluar);
    printInfo(L);

    judul("6. DELETE ALL");
    delAll(L);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;

    return 0;
}
```
### Output Unguided 1 :
![Screenshot Output Unguided 1_1](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2013/Unguided/Unguided%201/Screenshot%202026-12-16%20222823.png)
![Screenshot Output Unguided 1_2](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2013/Unguided/Unguided%201/Screenshot%202026-12-16%20222959.png)
![Screenshot Output Unguided 1_3](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2013/Unguided/Unguided%201/Screenshot%202026-12-16%20223019.png)

### Penjelasan Program
Program ini berisi implementasi semua fungsi di multilist.h. List induk dan list anaknya sama-sama berbentuk doubly linked list, dan setiap induk menyimpan list anaknya di field lanak. Di multilist.cpp, pencarian dilakukan dengan menggeser pointer bantu selama data belum ketemu, jadi kalau sampai ujung list hasilnya otomatis Nil. Untuk delP dan delPAnak, kalau datanya ada di posisi pertama dipakai delFirst, selain itu dipakai delAfter dari elemen sebelumnya, sehingga tidak perlu menulis ulang proses sambung pointernya. Saat induk dihapus, fungsi dealokasi menghapus anaknya satu per satu dulu baru induknya, supaya tidak ada memori yang tertinggal. Di main.cpp saya membuat beberapa fungsi bantu seperti tambahAnak, buangAnak, dan buangInduk agar baris yang berulang jadi lebih pendek. Urutan pengujiannya adalah insert induk, insert anak, pencarian, delete anak, delete induk, lalu delAll.

### 2. Buatlah ADT circular linked list untuk menyimpan data mahasiswa pada file circularlist.h, implementasikan pada circularlist.cpp, lalu coba pada main.cpp.

### a. circularlist.h
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct infotype
{
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef struct ElmList *address;

struct ElmList
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```
### b. circularlist.cpp
```C++
#include "circularlist.h"

static address cariTail(List L)
{
    address bantu = L.First;
    while (bantu != Nil && bantu->next != L.First)
    {
        bantu = bantu->next;
    }
    return bantu;
}

void createList(List &L)
{
    L.First = Nil;
}

address alokasi(infotype x)
{
    address baru = new ElmList;
    baru->info = x;
    baru->next = Nil;
    return baru;
}

void dealokasi(address &P)
{
    delete P;
    P = Nil;
}

void insertAfter(List &L, address Prec, address P)
{
    if (Prec == Nil || P == Nil)
    {
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = P;
    }
    else
    {
        insertAfter(L, cariTail(L), P);
    }
}

void insertFirst(List &L, address P)
{
    insertLast(L, P);
    L.First = P;
}

void deleteAfter(List &L, address Prec, address &P)
{
    P = Nil;
    if (L.First == Nil || Prec == Nil)
    {
        return;
    }
    P = Prec->next;
    if (P == Prec)
    {
        L.First = Nil;
    }
    else
    {
        Prec->next = P->next;
        if (P == L.First)
        {
            L.First = P->next;
        }
    }
    P->next = Nil;
}

void deleteFirst(List &L, address &P)
{
    deleteAfter(L, cariTail(L), P);
}

void deleteLast(List &L, address &P)
{
    address sebelum = cariTail(L);
    if (sebelum != Nil)
    {
        address tail = sebelum;
        while (sebelum->next != tail)
        {
            sebelum = sebelum->next;
        }
    }
    deleteAfter(L, sebelum, P);
}

address findElm(List L, infotype x)
{
    address bantu = L.First;
    if (bantu != Nil)
    {
        do
        {
            if (bantu->info.nim == x.nim)
            {
                return bantu;
            }
            bantu = bantu->next;
        } while (bantu != L.First);
    }
    return Nil;
}

void printInfo(List L)
{
    if (L.First == Nil)
    {
        cout << "List kosong" << endl;
        return;
    }
    address bantu = L.First;
    do
    {
        infotype m = bantu->info;
        cout << "Nama : " << m.nama << "\n"
             << "NIM : " << m.nim << "\n"
             << "L/P : " << m.jenis_kelamin << "\n"
             << "IPK : " << m.ipk << "\n"
             << endl;
        bantu = bantu->next;
    } while (bantu != L.First);
}
```
### c. main.cpp
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

void sisipSetelahNim(List &L, string nim, address baru)
{
    infotype kunci;
    kunci.nim = nim;
    insertAfter(L, findElm(L, kunci), baru);
}

int main()
{
    List L;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;

    insertFirst(L, createData("Danu", "04", 'l', 4.0));
    insertLast(L, createData("Fahmi", "06", 'l', 3.45));
    insertFirst(L, createData("Bobi", "02", 'l', 3.71));
    insertFirst(L, createData("Ali", "01", 'l', 3.3));
    insertLast(L, createData("Gita", "07", 'p', 3.75));

    sisipSetelahNim(L, "02", createData("Cindi", "03", 'p', 3.5));
    sisipSetelahNim(L, "04", createData("Eli", "05", 'p', 3.4));
    sisipSetelahNim(L, "07", createData("Hilmi", "08", 'l', 3.3));

    printInfo(L);

    return 0;
}
```
### Output Unguided 2 :
![Screenshot Output Unguided 2](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%2013/Unguided/Unguided%202/Screenshot%202026-12-16%20223222.png)

### Penjelasan Program
Program ini menyimpan data mahasiswa (nama, NIM, jenis kelamin, dan IPK) dalam circular linked list, jadi next pada elemen terakhir menunjuk lagi ke First. Di circularlist.cpp ada fungsi bantu cariTail untuk mencari elemen terakhir. insertLast cukup memanggil insertAfter pada elemen terakhir itu, sedangkan insertFirst memanggil insertLast lalu memindahkan First ke elemen baru, karena pada list melingkar posisinya sama-sama di antara elemen terakhir dan First. Proses hapus juga dibuat serupa, deleteFirst dan deleteLast sama-sama memanggil deleteAfter dengan Prec yang berbeda. findElm dan printInfo memakai perulangan do-while dan berhenti ketika sudah kembali ke First. Di main.cpp, delapan data mahasiswa dimasukkan dengan insertFirst, insertLast, dan insertAfter (lewat fungsi sisipSetelahNim), sehingga hasil tampilannya urut dari NIM 01 sampai 08.

## Kesimpulan
Multi Linked List memungkinkan satu elemen induk memiliki list anaknya sendiri sehingga data yang berhubungan secara hierarkis, seperti kategori dan menu makanan, dapat disimpan secara terstruktur. Operasi pada elemen anak selalu diawali dengan menemukan elemen induknya, dan penghapusan induk harus diikuti dengan penghapusan seluruh anaknya agar tidak terjadi memory leak. Pada Circular Linked List, elemen terakhir menunjuk kembali ke elemen pertama sehingga penelusuran list harus menggunakan First sebagai batas berhenti, bukan Nil. Melalui praktikum ini, penggunaan ADT yang dipisah menjadi file header, implementasi, dan program utama juga membuat kode lebih terstruktur dan mudah diuji.

## Referensi
[1] Laboratorium Informatika, Fakultas Informatika Telkom University. (2024). Modul 13: Multi Linked List, Praktikum Struktur Data. Bandung: Telkom University. 