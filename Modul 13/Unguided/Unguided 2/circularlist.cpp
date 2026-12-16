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