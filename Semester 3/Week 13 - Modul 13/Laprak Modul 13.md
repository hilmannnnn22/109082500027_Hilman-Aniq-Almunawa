<h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST </h1>
<p align="center">Hilman Aniq Almunawa - 109082500027</p>

## Dasar Teori
Linked List merupakan struktur data dinamis yang menyimpan sekumpulan elemen (node) secara beruntai menggunakan pointer sehingga pengalokasian dan dealokasi memori dapat dilakukan secara fleksibel saat program berjalan (Weiss, 2014). Pengembangan struktur ini untuk menangani relasi data yang kompleks adalah Multi Linked List, yaitu sekumpulan list berbeda yang saling terhubung membentuk relasi hierarkis antara list induk (parent list) dan list anak (child list), seperti hubungan antara data pegawai dan data anaknya (Modul 13 Struktur Data, Telkom University). Karena keterhubungan tersebut, setiap operasi penyisipan maupun penghapusan elemen anak harus diawali dengan pencarian posisi elemen induknya terlebih dahulu, dan apabila elemen induk dihapus, seluruh elemen pada list anak yang terhubung dengannya wajib ikut dihapus serta di-dealokasi agar tidak terjadi kebocoran memori (Weiss, 2014).

Selain relasi induk-anak, variasi lain dari senarai berantai adalah Circular Linked List, yaitu struktur di mana pointer berikutnya pada elemen terakhir tidak bernilai NULL, melainkan menunjuk kembali ke elemen pertama (First) sehingga membentuk lintasan melingkar tertutup (Goodrich et al., 2011). Menurut Mbejo et al. (2025), pemanfaatan struktur linked list yang dinamis sangat efektif untuk mengelola entitas data yang sering mengalami pembaruan seperti data mahasiswa, di mana bentuk sirkular memungkinkan penelusuran data dilakukan secara berkesinambungan dari node mana pun tanpa menemui titik akhir NULL, dengan syarat kondisi berhenti perulangan memeriksa apakah penelusuran telah kembali ke alamat elemen pertama.

## Guided 
### 1. mll.h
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
#### penjelasan guided 1
Pada file MLL.h, dibuat struktur data Multi Linked List (MLL) menggunakan representasi doubly linked list untuk mengelola data kategori makanan sebagai list induk (parent) dan data menu makanan sebagai list anak (child). Di dalam struct nodeParent terdapat variabel untuk menyimpan data kategori, pointer next dan prev, serta atribut L_Anak yang menghubungkannya dengan daftar elemen makanan di bawah kategori tersebut. Selain itu, dideklarasikan juga berbagai prototipe fungsi dan prosedur untuk mengelola MLL, mulai dari pengecekan dan inisialisasi list kosong, alokasi serta dealokasi memori, operasi penyisipan, penghapusan, pencarian, dan pembaruan data berdasarkan ID, hingga penampilan dan penghapusan seluruh isi list induk maupun anak.

### 2. mll.cpp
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
#### penjelasan guided 2
Pada file mll.cpp, dibuat implementasi dari seluruh fungsi dan prosedur yang ada pada mll.h untuk mengelola Multi Linked List. Di dalamnya terdapat fungsi isEmptyInduk, isEmptyAnak, createListInduk, dan createListAnak untuk mengecek serta menginisialisasi list kosong, sementara fungsi alokasi dan dealokasi mengatur penggunaan memori elemen parent maupun child secara dinamis. Proses manipulasi data dilakukan melalui prosedur insert dan delete (first, last, after) pada masing-masing list, di mana setiap penghapusan node parent otomatis menghapus seluruh node child yang dimilikinya agar tidak terjadi kebocoran memori. Selain itu, disediakan prosedur pencarian dan pembaruan data berdasarkan ID (findParentByID, updateDataParentByID, findChildByID, updateDataChildByID), prosedur penampilan isi list (printStrukturMLL, printListInduk, printListAnak), serta prosedur hapusListInduk dan hapusListAnak untuk membersihkan seluruh elemen dari memori.

### 3. main.cpp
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
#### penjelasan guided 3
Pada file main.cpp, dibuat program utama untuk menguji seluruh fungsi dan prosedur pada Multi Linked List dalam studi kasus menu restoran. Program diawali dengan menginisialisasi list induk kosong menggunakan createListInduk(L), lalu menambahkan tiga kategori makanan sebagai data parent (Makanan Berat, Minuman, dan Dessert) beserta beberapa item menu sebagai data child ke dalam masing-masing kategori tersebut. Setelah menampilkan struktur awal menu dengan printStrukturMLL, program menguji fitur pencarian data parent maupun child berdasarkan ID, pembaruan nama kategori serta nama dan harga makanan menggunakan updateDataParentByID dan updateDataChildByID, hingga penghapusan elemen anak dan elemen induk terakhir menggunakan deleteFirstChild dan deleteLastParent sebelum menampilkan susunan akhir menu ke layar.


## Unguided 1

### 1. multilist
```C++
multilist.h
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#define Nil NULL

using namespace std;

typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

/* Struct untuk menyimpan elemen anak dan pointer penunjuk elemen tetangganya */
struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

/* Struct untuk menyimpan list anak */
struct listanak {
    address_anak first;
    address_anak last;
};

/* Struct untuk menyimpan elemen induk, list anak, dan pointer penunjuk elemen tetangganya */
struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

/* Struct untuk menyimpan list induk */
struct listinduk {
    address first;
    address last;
};

/********* pengecekan apakah list kosong ***********/
boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

/********* pembuatan list kosong *********/
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

/********* manajemen memori *********/
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

/********* pencarian sebuah elemen list *********/
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmAnak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

/********* penambahan elemen **********/
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);

void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

/********* penghapusan sebuah elemen *********/
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);

void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

/********** proses semua elemen list *********/
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

/********** proses terhadap list **********/
void delAll(listinduk &L);

#endif

---------------------------------------------------------------------------------------------------------------------------------------

multilist.cpp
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

---------------------------------------------------------------------------------------------------------------------------------------

main.cpp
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
```
#### Output Unguided 1 :

##### Output 1
![Output Unguided 1](https://github.com/hilmannnnn22/109082500027_Hilman-Aniq-Almunawa/blob/bdaf90a5500119faa6fc27668120ae0f7c1a878e/Semester%203/Week%2013%20-%20Modul%2013/Unguided%201/Output-1.png)

#### penjelasan unguided 1 
Pada program Multi Linked List menggunakan representasi doubly linked list ini, dibuat struktur data pada file multilist.h yang mendefinisikan elemen_list_induk dan elemen_list_anak beserta pointer next dan prev, di mana setiap elemen induk memiliki atribut lanak untuk menghubungkannya dengan daftar elemen anak miliknya sendiri. Pada file multilist.cpp, diimplementasikan seluruh fungsi dan prosedur pengelolaan kedua list tersebut, mulai dari pengecekan list kosong, alokasi dan dealokasi memori, pencarian elemen beserta elemen pendahulunya, penambahan dan penghapusan elemen induk maupun anak, penghitungan jumlah elemen, hingga prosedur delAll, dengan memastikan bahwa setiap penghapusan elemen induk otomatis menghapus dan men-dealokasi seluruh elemen anak yang terhubung dengannya. Pada program utama main.cpp, list induk diinisialisasi kosong lalu diisi lima elemen induk (10, 20, 30, 40, dan 50) beserta beberapa elemen anak pada induk 10, 30, dan 50, kemudian dilakukan pengujian pencarian elemen, penghapusan sebagian elemen anak dan elemen induk secara bertahap hingga menyisakan induk 20, serta pengujian penghapusan menyeluruh menggunakan delAll sampai total elemen kembali menjadi nol.

## Unguided 2

### 2. circularlist
```C++
circularlist.h
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
#define Nil NULL

using namespace std;

struct infotype {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void CreateList(List &L);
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

---------------------------------------------------------------------------------------------------------------------------------------

circularlist.cpp
#include "circularlist.h"
#include <new>

void CreateList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new (nothrow) ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    if (P != Nil) {
        delete P;
        P = Nil;
    }
}

void insertFirst(List &L, address P) {
    if (P == Nil) {
        return;
    }
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P->next = L.First;
        L.First = P;
        last->next = L.First;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil || P == Nil) {
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (P == Nil) {
        return;
    }
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else if (L.First->next == L.First) {
        P = L.First;
        P->next = Nil;
        L.First = Nil;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P = L.First;
        L.First = L.First->next;
        last->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First == Nil || Prec == Nil) {
        P = Nil;
        return;
    }
    if (Prec->next == L.First) {
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else if (L.First->next == L.First) {
        P = L.First;
        P->next = Nil;
        L.First = Nil;
    } else {
        address prevLast = L.First;
        while (prevLast->next->next != L.First) {
            prevLast = prevLast->next;
        }
        P = prevLast->next;
        prevLast->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        return;
    }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}

---------------------------------------------------------------------------------------------------------------------------------------

main.cpp
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    /**
     * PR : mengalokasikan sebuah elemen list dengan info sesuai input
     * FS : address P menunjuk elemen dengan info sesuai input
     */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    CreateList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0f);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45f);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71f);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3f);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75f);
    insertLast(L, P1);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5f);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'l', 3.3f);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4f);
    insertAfter(L, P1, P2);

    printInfo(L);

    while (L.First != Nil) {
        deleteFirst(L, P1);
        dealokasi(P1);
    }

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Output Unguided 2](https://github.com/hilmannnnn22/109082500027_Hilman-Aniq-Almunawa/blob/bdaf90a5500119faa6fc27668120ae0f7c1a878e/Semester%203/Week%2013%20-%20Modul%2013/Unguided%202/Output-1.png)

#### penjelasan unguided 2
Pada program Singly Circular Linked List untuk mengelola data mahasiswa ini, dibuat struktur data pada file circularlist.h yang mendefinisikan struct infotype (menyimpan nama, nim, jenis_kelamin, dan ipk), ElmList beserta pointer next, serta List yang menunjuk ke elemen pertama (First). Pada file circularlist.cpp, diimplementasikan 11 primitif pengelolaan circular list mulai dari CreateList, alokasi, dan dealokasi memori, operasi penyisipan dan penghapusan elemen (insertFirst, insertAfter, insertLast, deleteFirst, deleteAfter, deleteLast), pencarian data berdasarkan NIM melalui findElm, hingga penampilan seluruh elemen menggunakan printInfo dengan menjaga pointer elemen terakhir selalu menunjuk kembali ke First. Pada program utama main.cpp, fungsi createData digunakan untuk mengalokasikan simpul baru dengan data mahasiswa, kemudian dimasukkan ke dalam list menggunakan kombinasi insertFirst, insertLast, serta pencarian findElm yang diikuti insertAfter hingga seluruh data tampil terurut dari NIM 01 sampai 08 sebelum seluruh elemen dihapus dan di-dealokasi dari memori.


## Kesimpulan
Berdasarkan praktikum Modul 13 mengenai Multi Linked List, dapat disimpulkan bahwa Multi Linked List merupakan struktur data dinamis yang menghubungkan beberapa list berbeda dalam satu relasi hierarkis, yaitu antara list induk dan list anak. Dalam praktikum ini, setiap elemen pada list induk tidak hanya menyimpan data utamanya, tetapi juga memiliki pointer yang menunjuk ke list anak miliknya sendiri seperti pada studi kasus kategori menu restoran maupun relasi data induk dan anak. Karena adanya keterhubungan tersebut, setiap proses penambahan, pencarian, maupun penghapusan elemen anak harus selalu diawali dengan menelusuri elemen induknya terlebih dahulu. Selain itu, ketika suatu elemen induk dihapus, seluruh elemen anak yang terhubung dengannya juga harus ikut dihapus dan didealokasi agar tidak terjadi kebocoran memori.

Pada praktikum ini juga dipelajari penerapan Singly Circular Linked List untuk mengelola data mahasiswa, di mana pointer penunjuk berikutnya pada elemen terakhir tidak bernilai NULL melainkan menunjuk kembali ke elemen pertama sehingga membentuk lintasan melingkar. Kondisi tersebut membuat penelusuran elemen tidak memiliki ujung akhir seperti linked list biasa, sehingga perulangan wajib berhenti tepat saat pointer kembali menunjuk ke elemen pertama. Melalui praktikum ini, saya menjadi lebih memahami cara mengatur keterkaitan pointer antarlist secara teliti serta pentingnya manajemen memori saat melakukan penghapusan data bertingkat.

## Referensi
[1] Modul 13. (t.t.). Multi Linked List (hlm. 92–101). Modul Praktikum Struktur Data, Telkom University.

[2] Weiss, M. A. (2014). Data Structures and Algorithm Analysis in C++ (4th ed.). Pearson Education.

[3] Goodrich, M. T., Tamassia, R., & Mount, D. M. (2011). Data Structures and Algorithms in C++ (2nd ed.). John Wiley & Sons.

[4] Mbejo, M. T., Nopa, L. A., Putri, J. S., & Risky, M. (2025). Analisis Struktur Data Linked List dalam Pengolahan Data Mahasiswa. Jurnal Sains Informatika Terapan (JSIT), 4(2), 441–444. https://doi.org/10.62357/jsit.v4i2.591