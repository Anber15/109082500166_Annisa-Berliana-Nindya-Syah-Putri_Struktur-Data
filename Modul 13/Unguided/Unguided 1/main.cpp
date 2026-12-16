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