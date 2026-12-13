#include "multilist.h"
#include <new>

/********* pengecekan apakah list kosong ***********/
boolean ListEmpty(listinduk L) {
    return (L.first == Nil && L.last == Nil);
}

boolean ListEmptyAnak(listanak L) {
    return (L.first == Nil && L.last == Nil);
}

/********* pembuatan list kosong *********/
void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

/********* manajemen memori *********/
address alokasi(infotypeinduk P) {
    address Q = new (nothrow) elemen_list_induk;
    if (Q != Nil) {
        Q->info = P;
        CreateListAnak(Q->lanak);
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new (nothrow) elemen_list_anak;
    if (Q != Nil) {
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

void dealokasi(address P) {
    if (P != Nil) {
        address_anak PAnak;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, PAnak);
            dealokasiAnak(PAnak);
        }
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        delete P;
    }
}

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    if (P == Nil) {
        return false;
    }
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean fFindElmAnak(listanak Lanak, address_anak P) {
    if (P == Nil) {
        return false;
    }
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (ListEmpty(L) || P == Nil || P == L.first) {
        return Nil;
    }
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return Q->prev;
        }
        Q = Q->next;
    }
    return Nil;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (ListEmptyAnak(Lanak)) {
        return Nil;
    }
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if ((P != Nil && Q == P && Q->info == X) || (P == Nil && Q->info == X)) {
            if (Q == Lanak.first) {
                return Nil;
            }
            return Q->prev;
        }
        Q = Q->next;
    }
    return Nil;
}

/********* penambahan elemen **********/
void insertFirst(listinduk &L, address P) {
    if (P == Nil) {
        return;
    }
    P->next = Nil;
    P->prev = Nil;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil || ListEmpty(L)) {
        return;
    }
    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) {
        return;
    }
    P->next = Nil;
    P->prev = Nil;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) {
        return;
    }
    P->next = Nil;
    P->prev = Nil;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil || ListEmptyAnak(L)) {
        return;
    }
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) {
        return;
    }
    P->next = Nil;
    P->prev = Nil;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

/********* penghapusan sebuah elemen *********/
static void clearAnak(listanak &LAnak) {
    address_anak PAnak;
    while (!ListEmptyAnak(LAnak)) {
        delFirstAnak(LAnak, PAnak);
        dealokasiAnak(PAnak);
    }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    clearAnak(P->lanak);
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = L.first->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    clearAnak(P->lanak);
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = L.last->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (ListEmpty(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    if (Prec->next == L.last) {
        delLast(L, P);
    } else {
        P = Prec->next;
        clearAnak(P->lanak);
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P != Nil) {
        address deletedNode = Nil;
        if (P == L.first) {
            delFirst(L, deletedNode);
        } else if (P == L.last) {
            delLast(L, deletedNode);
        } else {
            delAfter(L, deletedNode, P->prev);
        }
        dealokasi(deletedNode);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = L.first->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = L.last->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (ListEmptyAnak(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    if (Prec->next == L.last) {
        delLastAnak(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P != Nil) {
        address_anak deletedNode = Nil;
        if (P == L.first) {
            delFirstAnak(L, deletedNode);
        } else if (P == L.last) {
            delLastAnak(L, deletedNode);
        } else {
            delAfterAnak(L, deletedNode, P->prev);
        }
        dealokasiAnak(deletedNode);
    }
}

/********** proses semua elemen list *********/
void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak ada anak)";
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << P->info;
        if (P->next != Nil) {
            cout << " <-> ";
        }
        P = P->next;
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong." << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "Induk [" << P->info << "] (Jumlah Anak: " << nbListAnak(P->lanak) << ") -> Anak: ";
        printInfoAnak(P->lanak);
        cout << endl;
        P = P->next;
    }
}

int nbList(listinduk L) {
    int count = 0;
    address P = L.first;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

int nbListAnak(listanak Lanak) {
    int count = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

/********** proses terhadap list **********/
void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
