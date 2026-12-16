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