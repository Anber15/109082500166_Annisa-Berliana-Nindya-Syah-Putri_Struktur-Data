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