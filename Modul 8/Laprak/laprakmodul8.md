# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE </h1>
<p align="center">Annisa Berliana Nindya Syah Putri - 109082500166</p>

## Dasar Teori

### A. Konsep Dasar dan Prinsip Kerja Queue<br/>
Queue merupakan struktur data linear yang prinsip kerjanya dapat dianalogikan dengan sistem antrean di dunia nyata, seperti halnya antrean pada loket pembelian tiket kereta api. Prinsip fundamental yang dianut oleh struktur data ini adalah FIFO (First In First Out), yang berarti elemen atau data yang pertama kali masuk ke dalam antrean akan menjadi elemen pertama yang diproses atau dikeluarkan. Dalam implementasinya menggunakan bahasa pemrograman, Queue dapat dibangun menggunakan dua pendekatan utama, yaitu representasi linked list (pointer) dan representasi tabel (array). Operasi utama yang terjadi pada Queue dibatasi hanya pada dua ujung, yaitu penyisipan (Insert atau Enqueue) yang selalu dilakukan pada bagian belakang (Tail), dan pengambilan (Delete atau Dequeue) yang selalu dilakukan pada bagian depan (Head).

### B. Queue dengan Representasi Pointer (Linked List)
Pada representasi linked list, struktur Queue sebenarnya tidak jauh berbeda dengan operasi list linear biasa, namun penggunaannya menjadi lebih sederhana karena pembatasan akses hanya pada Head dan Tail. Setiap elemen dalam Queue pointer disimpan dalam sebuah node (misalnya elmQueue) yang terdiri dari info (data) dan next (pointer ke elemen berikutnya). Struktur Queue itu sendiri didefinisikan memiliki dua pointer utama, yaitu head yang menunjuk elemen terdepan dan tail yang menunjuk elemen terbelakang. Queue dinyatakan dalam kondisi kosong apabila head bernilai Nil. Karena menggunakan pointer, representasi ini bersifat dinamis, tidak memiliki batasan jumlah antrean yang tetap, dan memerlukan manajemen memori manual melalui proses alokasi saat menambah elemen dan dealokasi saat menghapus elemen. Primitif-primitif standar yang digunakan dalam ADT Queue pointer meliputi CreateQueue, isEmpty, alokasi, dealokasi, insert, delete, printInfo, nbList, dan delAll.

### C. Queue dengan Representasi Tabel (Array)
Berbeda dengan representasi pointer, Queue dengan representasi tabel menggunakan array statis yang memiliki kapasitas maksimum tertentu. Perbedaan mendasar antara kedua representasi ini terletak pada manajemen memori dan batasan jumlah elemen. Representasi tabel tidak memerlukan manajemen memori dinamis (alokasi/dealokasi) karena ukuran array sudah ditentukan sejak awal, namun konsekuensinya adalah jumlah antrean menjadi terbatas. Berdasarkan cara pengelolaan indeks Head dan Tail di dalam array, terdapat tiga alternatif mekanisme implementasi yang masing-masing memiliki karakteristik algoritma tersendiri.

### D. Mekanisme Alternatif pada Representasi Tabel
Alternatif pertama menggunakan mekanisme di mana Tail merepresentasikan indeks elemen terakhir, sedangkan Head selalu berada di posisi awal selama Queue tidak kosong. Algoritma penghapusan pada alternatif ini dilakukan dengan mengambil nilai elemen Head, kemudian menggeser seluruh elemen di belakangnya maju satu posisi ke depan, dan akhirnya memundurkan nilai Tail. Meskipun algoritma ini sangat mencerminkan pergeseran fisik orang yang sedang mengantre di dunia nyata, pendekatan ini dinilai tidak efisien karena membutuhkan proses pergeseran data setiap kali terjadi penghapusan.

Alternatif kedua mengatasi inefisiensi pada alternatif pertama dengan membiarkan Head ikut "bergerak" maju saat terjadi penghapusan elemen, sehingga tidak ada proses pergeseran data yang dilakukan saat Dequeue. Namun, mekanisme ini memunculkan masalah baru yang disebut kondisi "penuh semu", di mana Tail sudah mencapai indeks maksimum array padahal bagian depan array (sebelum Head) masih kosong. Untuk menangani kondisi ini, pergeseran elemen baru dilakukan secara paksa untuk menciptakan ruang kosong, namun pergeseran ini hanya dilakukan pada kondisi khusus yaitu ketika Tail benar-benar sudah mencapai IndexMax.

Alternatif ketiga, atau yang sering disebut sebagai circular buffer, menyelesaikan masalah penuh semu dengan membuat indeks Head dan Tail "berputar" mengelilingi tabel. Ketika indeks mencapai batas maksimum array, indeks berikutnya akan kembali ke posisi awal. Dengan mekanisme melingkar ini, tidak diperlukan sama sekali proses pergeseran elemen baik saat penambahan maupun penghapusan, sehingga ruang tabel dapat dimanfaatkan secara sangat efisien. Salah satu variasi dari alternatif ini adalah mengganti peran Tail dengan variabel Count yang secara eksplisit menyimpan jumlah elemen di dalam Queue, sehingga penambahan elemen tetap memerlukan kalkulasi posisi Tail.


## Guided
### Guided 1
#### 1. Queue
##### Code Program
###### a. queue.h
```C++
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotype;
typedef struct elmQ *address;

struct elmQ{
   infotype info;
   address next;
};

struct queue {
   address head, tail;
};

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);
address alokasi(infotype X);
void dealokasi(address P);
address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);
void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);
void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif 
```

###### b. queue.cpp
```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) { //enqueue
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) { //dequeue
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}
```

###### c. main.cpp
```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    queue Q;
    address P; 

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}
```

#### Penjelasan Program
Program ini mengimplementasikan struktur data Queue menggunakan representasi pointer (linked list). Queue dikelola melalui dua pointer utama, yaitu head yang menunjuk elemen terdepan dan tail yang menunjuk elemen terbelakang. Operasi enqueue dilakukan dengan menyambungkan node baru ke next milik tail, lalu memindahkan tail ke node baru tersebut. Sebaliknya, operasi dequeue mengambil node dari posisi head, memajukan head ke node berikutnya, dan melakukan dealokasi memori pada node yang diambil. Program utama menguji fungsi-fungsi tersebut dengan memasukkan data 5, 2, dan 7, kemudian mengambil satu elemen terdepan untuk ditampilkan.

#### 2. Queue-Array
##### Code Program
###### a. queue-array.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif
```

###### b. queue-array.cpp
```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

// NOTE : 
// Implementasi 1 = head diam, tail bergerak (Queue Linear Statis, kerana head nya tetap diam)
// Implementasi 2 = head bergerak, tail bergerak (Queue Linear Dinamis, karena head & tail nya sama-sama bergerak)
// Implementasi 3 = head dan tail berputar (Queue Circular, karena jika udh mentok tapi masih ada space, diputar sehingga tail bisa ada didepan head)

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

//isFull implmenetasi 1
bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

// //isFull implementasi 2
// bool isFull(queue Q){
//     if(Q.head == 0 && Q.tail == MAKSIMAL - 1){
//         return true;
//     } else {
//         return false;
//     }
// }

// //isFull implementasi 3
// bool isFull(queue Q){
//     if((Q.tail + 1) % MAKSIMAL == Q.head){
//         return true;
//     } else {
//         return false;
//     }
// }

void CreateQueue(queue &Q){ //terbentuk queue dengan head = -1 dan tail = -1 
    Q.head = -1;
    Q.tail = -1;
}
 

//enqueue implementasi 1
void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

// //enQueue implementasi 2
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             if(Q.tail == MAKSIMAL - 1){ // penuh semu, geser elemen ke kiri
//                 int selisih = Q.head;
//                 for(int i = Q.head; i <= Q.tail; i++){
//                     Q.nama[i - selisih] = Q.nama[i];
//                 }
//                 Q.tail = Q.tail - selisih;
//                 Q.head = 0;
//             }
//             Q.tail++;
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

// //enQueue implementasi 3
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             Q.tail = (Q.tail + 1) % MAKSIMAL; // bergerak melingkar
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

//dequeue implementasi 1
void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] =  Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){ //kalo semua isi queue nya udh dikeluarin, set head & tail ke -1
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

// //dequeue implementasi 2
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         Q.head++;
//         if(Q.head > Q.tail){ //kalo elemennya udh abis (head akan lebih 1 dari tail), maka reset ulang head & tail ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         }
//     }
// }

// //deQueue implementasi 3
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         if(Q.head == Q.tail){ //kalo elemennya tinggal 1, langsungkan saja head & tail nya reset ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         } else {
//             Q.head = (Q.head + 1) % MAKSIMAL; // bergerak melingkar
//         }
//     }
// }

//viewQueue implementasi 1 & 2
void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i -  Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// //viewQueue implementasi 3
// void viewQueue(queue Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         int i = Q.head;
//         int count = 1;
//         while(true){
//             cout << count << ". " << Q.nama[i] << endl;
//             if(i == Q.tail){
//                 break;
//             }
//             i = (i + 1) % MAKSIMAL;
//             count++;
//         }   
//     }
// }
```

###### c. main.cpp
```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    // deQueue(Q);
    // deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```

#### Penjelasan Program
Program ini merepresentasikan Queue menggunakan array berkapasitas 5 elemen untuk menyimpan data bertipe string. Mekanisme yang digunakan adalah Alternatif 1, di mana posisi head tetap diam pada indeks pertama selama queue terisi. Setiap kali fungsi enQueue dipanggil, indeks tail dimajukan untuk menampung data baru. Saat fungsi deQueue dieksekusi, elemen pada indeks head dihapus dan seluruh elemen di belakangnya digeser ke depan menggunakan perulangan, kemudian indeks tail dimundurkan. Jika queue menjadi kosong, kedua indeks dikembalikan ke nilai -1.

## Unguided 
### Unguided 1
#### 1. Buatlah ADT Queue menggunakan ARRAY sebagai berikut di dalam file “queue.h”:  
```text
Type infotype: integer 
Type Queue: < 
    info : array [5] of infotype {index array dalam C++ dimulai dari 0} 
    head, tail : integer 
>
procedure CreateQueue(input/output Q: Queue) 
function isEmptyQueue(Q: Queue) → boolean
function isFullQueue(Q: Queue) → boolean
procedure enqueue (input/output Q: Queue, input x: infotype)
function dequeue (input/output Q: Queue) → infotype
procedure printInfo (input Q: Queue)
```
#### Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 1 (head diam, tail bergerak).
```cpp
int main() 
{  
    cout << "Hello world!" << endl;  
    Queue Q;  
    createQueue(Q);

    cout<<"----------------------"<<endl;
    cout<<" H - T \t | Queue info"<<endl;
    cout<<"----------------------"<<endl;
    printInfo(Q);
    enqueue(Q,5); printInfo(Q);
    enqueue(Q,2); printInfo(Q);
    enqueue(Q,7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q,4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
} 
``` 
##### Code Program
###### a. queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
using namespace std;

typedef int infotype;
struct Queue {
    infotype info[5];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

###### b. queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.tail == 4);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype data = Q.info[Q.head];
    for (int i = Q.head; i < Q.tail; i++) {
        Q.info[i] = Q.info[i + 1];
    }
    Q.tail--;
    if (Q.tail < 0) {
        Q.head = -1;
        Q.tail = -1;
    }
    return data;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t| ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```

###### c. main.cpp
```C++
#include "queue.h"

int main() {
    cout << "Hello world!" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t| Queue info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```
#### Output Unguided 1 :
![Screenshot Output Unguided 1](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%208/Unguided/Unguided%201/Screenshot%202026-11-25%20211934.png)

#### Penjelasan Program
Program ini mengimplementasikan Queue berbasis array dengan mekanisme Alternatif 1. Indeks head selalu berada di posisi 0 selama queue memiliki elemen. Fungsi enqueue menambahkan data dengan memajukan indeks tail, sedangkan fungsi dequeue mengambil data pada indeks head, menggeser sisa elemen ke depan menggunakan perulangan, dan memundurkan indeks tail. Jika tail bernilai kurang dari 0, queue dikembalikan ke kondisi kosong dengan mengatur head dan tail menjadi -1.

### Unguided 2
#### 2. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 2 (head bergerak, tail bergerak).
##### Code Program
###### a. queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
using namespace std;

typedef int infotype;
struct Queue {
    infotype info[5];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

###### b. queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.head == 0 && Q.tail == 4);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            if (Q.tail == 4) {
                int selisih = Q.head;
                for (int i = Q.head; i <= Q.tail; i++) {
                    Q.info[i - selisih] = Q.info[i];
                }
                Q.tail = Q.tail - selisih;
                Q.head = 0;
            }
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype data = Q.info[Q.head];
    Q.head++;
    if (Q.head > Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    }
    return data;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t| ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```

###### c. main.cpp
```C++
#include "queue.h"

int main() {
    cout << "Hello world!" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t| Queue info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```

#### Output Unguided 2 :
![Screenshot Output Unguided 2](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%208/Unguided/Unguided%202/Screenshot%202026-11-25%20212227.png)

#### Penjelasan Program
Program ini menggunakan mekanisme Alternatif 2, di mana indeks head dan tail sama-sama bergerak maju. Operasi dequeue hanya memajukan indeks head tanpa menggeser elemen, sehingga lebih efisien. Namun, kondisi penuh semu dapat terjadi ketika tail mencapai indeks maksimum array. Untuk mengatasinya, fungsi enqueue akan menggeser seluruh elemen aktif ke awal array dan mereset head menjadi 0 sebelum menambahkan data baru, namun pergeseran ini hanya dilakukan jika tail sudah mentok di indeks terakhir.

### Unguided 3
#### 3. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 3 (head dan tail berputar)
##### Code Program
###### a. queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
using namespace std;

typedef int infotype;
struct Queue {
    infotype info[5];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

###### b. queue.cpp
```C++
#include "queue.h"
#define MAXQ 5

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (!isEmptyQueue(Q) && (Q.tail + 1) % MAXQ == Q.head);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAXQ;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype data = Q.info[Q.head];
    if (Q.head == Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head = (Q.head + 1) % MAXQ;
    }
    return data;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t| ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        int idx = Q.head;
        while (true) {
            cout << Q.info[idx] << " ";
            if (idx == Q.tail) break;
            idx = (idx + 1) % MAXQ;
        }
    }
    cout << endl;
}
```

###### c. main.cpp
```C++
#include "queue.h"

int main() {
    cout << "Hello world!" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t| Queue info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}
```
#### Output Unguided 3 :
![Screenshot Output Unguided 3](https://github.com/Anber15/109082500166_Annisa-Berliana-Nindya-Syah-Putri_Struktur-Data/blob/main/Modul%208/Unguided/Unguided%203/Screenshot%202026-11-25%20212619.png)

#### Penjelasan Program
Program ini menerapkan mekanisme Alternatif 3 atau circular buffer, di mana indeks head dan tail bergerak melingkar menggunakan operasi modulo. Mekanisme ini menghilangkan kebutuhan akan pergeseran elemen, baik saat penghapusan maupun saat terjadi penuh semu, sehingga ruang array dapat dimanfaatkan secara optimal. Kondisi penuh dideteksi ketika (tail + 1) % MaxQ sama dengan head. Fungsi printInfo menggunakan perulangan while dengan increment modulo untuk menampilkan elemen secara berurutan mengikuti arah putaran indeks.

## Kesimpulan
Berdasarkan serangkaian percobaan pada Modul 8, dapat ditarik kesimpulan bahwa Queue adalah struktur data linear yang menerapkan prinsip antrean atau FIFO (First In First Out). Perbedaan mendasar antara implementasi berbasis pointer dan array terletak pada manajemen memori dan batasan kapasitas. Queue berbasis pointer menawarkan fleksibilitas ukuran yang dinamis dengan konsekuensi pengelolaan memori manual, sedangkan Queue berbasis array menawarkan kesederhanaan implementasi dengan kapasitas yang telah ditentukan di awal.

Selain itu, praktikum ini membuktikan bahwa pemilihan mekanisme pada representasi array sangat memengaruhi efisiensi program. Mekanisme head diam terbukti boros waktu komputasi akibat proses pergeseran data setiap kali terjadi penghapusan. Mekanisme head bergerak mengatasi hal tersebut namun memunculkan inefisiensi ruang berupa kondisi penuh semu. Oleh karena itu, mekanisme circular buffer (Alternatif 3) menjadi solusi paling optimal karena memanfaatkan aritmatika modulo untuk menggunakan ulang indeks array tanpa perlu menggeser data, sehingga waktu eksekusi dan pemanfaatan memori menjadi jauh lebih efektif.

## Referensi
Tim Asisten Laboratorium Struktur Data. (2024). Modul Praktikum Struktur Data 8: Queue. Bandung: Fakultas Informatika, Telkom University.