#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== 1. INISIALISASI LIST ===" << endl;
    cout << "List induk kosong? " << (ListEmpty(L) ? "Ya" : "Tidak") << endl;
    printInfo(L);
    cout << endl;

    cout << "=== 2. INSERT ELEMEN INDUK (insertFirst, insertLast, insertAfter) ===" << endl;
    insertFirst(L, alokasi(20));
    insertFirst(L, alokasi(10));
    insertLast(L, alokasi(40));
    insertLast(L, alokasi(50));

    address PInduk20 = findElm(L, 20);
    if (PInduk20 != Nil) {
        insertAfter(L, alokasi(30), PInduk20);
    }

    printInfo(L);
    cout << "Total elemen induk: " << nbList(L) << endl << endl;

    cout << "=== 3. INSERT ELEMEN ANAK PADA INDUK TERTENTU ===" << endl;
    address PInduk10 = findElm(L, 10);
    if (PInduk10 != Nil) {
        insertFirstAnak(PInduk10->lanak, alokasiAnak(102));
        insertFirstAnak(PInduk10->lanak, alokasiAnak(101));
        insertLastAnak(PInduk10->lanak, alokasiAnak(104));
        address_anak PAnak102 = findElm(PInduk10->lanak, 102);
        if (PAnak102 != Nil) {
            insertAfterAnak(PInduk10->lanak, alokasiAnak(103), PAnak102);
        }
    }

    address PInduk30 = findElm(L, 30);
    if (PInduk30 != Nil) {
        insertLastAnak(PInduk30->lanak, alokasiAnak(301));
        insertLastAnak(PInduk30->lanak, alokasiAnak(302));
        insertLastAnak(PInduk30->lanak, alokasiAnak(303));
    }

    address PInduk50 = findElm(L, 50);
    if (PInduk50 != Nil) {
        insertFirstAnak(PInduk50->lanak, alokasiAnak(501));
        insertLastAnak(PInduk50->lanak, alokasiAnak(502));
    }

    printInfo(L);
    cout << endl;

    cout << "=== 4. PENCARIAN ELEMEN INDUK & ANAK ===" << endl;
    cout << "fFindElm(L, PInduk30): " << (fFindElm(L, PInduk30) ? "Ditemukan" : "Tidak ditemukan") << endl;
    address prevInduk30 = findBefore(L, PInduk30);
    if (prevInduk30 != Nil) {
        cout << "Elemen induk sebelum 30 adalah: " << prevInduk30->info << endl;
    }

    if (PInduk10 != Nil) {
        address_anak PAnak103 = findElm(PInduk10->lanak, 103);
        cout << "fFindElmAnak(Induk 10, Anak 103): "
             << (fFindElmAnak(PInduk10->lanak, PAnak103) ? "Ditemukan" : "Tidak ditemukan") << endl;
        address_anak prevAnak103 = findBeforeAnak(PInduk10->lanak, 103, PAnak103);
        if (prevAnak103 != Nil) {
            cout << "Elemen anak sebelum 103 pada Induk 10 adalah: " << prevAnak103->info << endl;
        }
    }
    cout << endl;

    cout << "=== 5. PENGHAPUSAN ELEMEN ANAK (delFirstAnak, delAfterAnak, delLastAnak, delPAnak) ===" << endl;
    if (PInduk10 != Nil) {
        address_anak hapusAnak = Nil;

        delFirstAnak(PInduk10->lanak, hapusAnak);
        cout << "delFirstAnak pada Induk 10 -> dihapus: " << hapusAnak->info << endl;
        dealokasiAnak(hapusAnak);

        address_anak precAnak = findElm(PInduk10->lanak, 102);
        delAfterAnak(PInduk10->lanak, hapusAnak, precAnak);
        cout << "delAfterAnak setelah 102 pada Induk 10 -> dihapus: " << hapusAnak->info << endl;
        dealokasiAnak(hapusAnak);

        delLastAnak(PInduk10->lanak, hapusAnak);
        cout << "delLastAnak pada Induk 10 -> dihapus: " << hapusAnak->info << endl;
        dealokasiAnak(hapusAnak);
    }

    if (PInduk30 != Nil) {
        cout << "delPAnak(302) pada Induk 30" << endl;
        delPAnak(PInduk30->lanak, 302);
    }

    printInfo(L);
    cout << endl;

    cout << "=== 6. PENGHAPUSAN ELEMEN INDUK BESERTA ANAKNYA (delP, delFirst, delAfter, delLast) ===" << endl;
    cout << "Menghapus Induk 30 dengan delP (beserta seluruh anaknya)..." << endl;
    delP(L, 30);

    address hapusInduk = Nil;
    delFirst(L, hapusInduk);
    cout << "delFirst Induk -> dihapus: " << hapusInduk->info << endl;
    dealokasi(hapusInduk);

    PInduk20 = findElm(L, 20);
    if (PInduk20 != Nil) {
        delAfter(L, hapusInduk, PInduk20);
        cout << "delAfter setelah Induk 20 -> dihapus: " << hapusInduk->info << endl;
        dealokasi(hapusInduk);
    }

    delLast(L, hapusInduk);
    cout << "delLast Induk -> dihapus: " << hapusInduk->info << endl;
    dealokasi(hapusInduk);

    printInfo(L);
    cout << "Total elemen induk tersisa: " << nbList(L) << endl << endl;

    cout << "=== 7. PENGHAPUSAN SELURUH ELEMEN (delAll) ===" << endl;
    insertLast(L, alokasi(60));
    address PInduk60 = findElm(L, 60);
    if (PInduk60 != Nil) {
        insertLastAnak(PInduk60->lanak, alokasiAnak(601));
        insertLastAnak(PInduk60->lanak, alokasiAnak(602));
    }
    cout << "Sebelum delAll:" << endl;
    printInfo(L);

    delAll(L);
    cout << "Setelah delAll:" << endl;
    printInfo(L);
    cout << "Total elemen induk: " << nbList(L) << endl;

    return 0;
}