# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA) </h1>
<p align="center">Hilman Aniq Almunawa - 109082500027</p>

## Dasar Teori
Rekursif merupakan suatu proses pengulangan di dalam pemrograman di mana sebuah fungsi atau prosedur memanggil dirinya sendiri secara berulang selama kondisi pemanggilan masih terpenuhi. Subprogram rekursif bekerja menyerupai prinsip induksi matematika dan wajib memiliki dua komponen utama, yaitu kondisi khusus (base case) yang berfungsi untuk menghentikan pemanggilan dirinya sendiri, serta bagian pemanggilan diri sendiri dengan parameter yang mendekati kondisi berhenti tersebut. Penggunaan fungsi rekursif membuat penulisan kode menjadi lebih ringkas dan mudah dipahami untuk permasalahan yang memiliki pola penyelesaian teratur. Namun, di balik kesederhanaan penulisannya, pendekatan rekursif membutuhkan alokasi memori dan waktu eksekusi yang lebih besar karena sistem harus menyimpan activation record serta variabel lokal pada setiap tahap pemanggilannya.

Berbeda dengan struktur data linear seperti list, stack, dan queue, tree atau pohon merupakan struktur data non-linear yang merepresentasikan hubungan hierarkis antar elemen data. Secara teori graf, tree didefinisikan sebagai graf tak berarah yang terhubung dan tidak mengandung sirkuit, di mana terdapat tepat satu simpul tanpa pendahulu yang disebut akar (root), sedangkan setiap simpul lainnya hanya memiliki satu simpul pendahulu (parent). Beberapa istilah dasar pada tree meliputi anak (child), saudara kandung (sibling), lintasan (path), derajat (degree) yang menyatakan jumlah anak dari suatu simpul, daun (leaf) untuk simpul yang tidak memiliki anak, simpul dalam (internal node), serta tinggi atau kedalaman (height/depth) yang menunjukkan jumlah maksimum simpul pada suatu cabang pohon.

Salah satu bentuk pengembangan tree yang paling sering diterapkan dalam pemrograman adalah Binary Tree dan Binary Search Tree (BST). Binary Tree merupakan struktur pohon yang setiap simpulnya paling banyak hanya memiliki dua anak, yaitu anak kiri (left child) dan anak kanan (right child). Binary Search Tree memiliki aturan pengurutan khusus di mana setiap simpul pada subpohon kiri harus memiliki nilai lebih kecil daripada induknya, sedangkan setiap simpul pada subpohon kanan harus memiliki nilai lebih besar daripada induknya. Menurut Cormen et al. (2009), struktur BST memungkinkan operasi dasar seperti pencarian (search), penyisipan (insert), dan penghapusan (delete) dilakukan secara efisien mengikuti jalur perbandingan nilai pada setiap tingkat pohon. Selain operasi dasar tersebut, penelusuran (traversal) pada Binary Tree dapat dilakukan secara rekursif melalui tiga metode utama, yaitu Pre-order (kunjungi akar, subpohon kiri, lalu subpohon kanan), In-order (kunjungi subpohon kiri, akar, lalu subpohon kanan), dan Post-order (kunjungi subpohon kiri, subpohon kanan, lalu akar).

## Guided 1 rekursif
### 1. rekursif.h
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

int pangkat_2(int x);

#endif
```
#### penjelasan guided 1
Pada file rekursif.h, dibuat deklarasi prototipe fungsi yang digunakan untuk menghitung nilai perpangkatan 2 secara rekursif. Di dalamnya terdapat header guard #ifndef REKURSIF_H dan #define REKURSIF_H yang berfungsi mencegah terjadinya deklarasi ganda apabila file header dipanggil lebih dari satu kali. Selain itu, dideklarasikan fungsi pangkat_2 dengan parameter x bertipe integer yang nantinya akan mengembalikan hasil perhitungan pangkat 2 dalam tipe integer.

### 2. rekursif.cpp
```C++
#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    }
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```
#### penjelasan guided 2
Pada file rekursif.cpp, dibuat implementasi dari fungsi pangkat_2 untuk menghitung perpangkatan bilangan 2 secara rekursif. Di dalam fungsi tersebut terdapat kondisi khusus (base case) if (x == 0) yang akan mengembalikan nilai 1 sebagai titik berhenti pemanggilan fungsi. Apabila nilai x belum mencapai 0, fungsi akan masuk ke bagian else dan terus memanggil dirinya sendiri melalui perintah 2 * pangkat_2(x - 1) hingga kondisi berhenti terpenuhi.

### 3. main.cpp
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan0" << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }
    
    return 0;
}
```
#### penjelasan guided 3
Pada file main.cpp, dibuat program utama untuk menjalankan dan menguji fungsi rekursif pangkat_2. Program dimulai dengan meminta pengguna memasukkan nilai bilangan bulat x sebagai nilai pangkat yang akan dihitung. Selanjutnya, dilakukan pengecekan kondisi menggunakan percabangan if (x < 0) untuk memastikan input yang dimasukkan tidak bernilai negatif. Apabila nilai x lebih besar atau sama dengan 0, program akan memanggil fungsi pangkat_2(x) dan menampilkan hasil perhitungan perpangkatan 2 ke layar.

## Guided 2 bst
### 1. bst.h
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
#### penjelasan guided 1
Pada file BST.h, dibuat struktur data Binary Search Tree (BST) menggunakan representasi linked list untuk menyimpan data bertipe integer. Di dalam struct BST terdapat variabel angka untuk menyimpan nilai elemen, serta pointer left dan right yang menunjuk ke simpul anak kiri (left child) dan anak kanan (right child). Selain itu, dideklarasikan berbagai prototipe fungsi dan prosedur untuk mengelola tree, mulai dari manajemen memori dan inisialisasi (isEmpty, createTree, alokasi, dealokasi), operasi utama seperti penambahan, pencarian, dan penghapusan data (insertNode, searchByData, deleteNode), penelusuran isi tree (preOrder, inOrder, postOrder), hingga fungsi bantu untuk mencari nilai terkecil dan terbesar (mostLeft, mostRight), menghapus seluruh tree (deleteTree), serta menghitung ukuran dan tinggi tree (size, height).

### 2. bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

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
    if (isEmpty(tree) == true)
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

            // menampilkan parentnya & pengecekan sibling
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

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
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
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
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
        return false; // data tidak ditemukan di subtree ini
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
    if (isEmpty(tree) == true)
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
#### penjelasan guided 2
Pada file bst.cpp, dibuat implementasi dari fungsi dan prosedur untuk mengelola Binary Search Tree menggunakan linked list. Fungsi isEmpty dan createTree digunakan untuk mengecek dan menginisialisasi tree kosong, sementara alokasi dan dealokasi berfungsi untuk mengatur penggunaan memori simpul. Proses penambahan data dilakukan melalui prosedur rekursif insertNode yang menempatkan simpul baru ke subpohon kiri jika nilainya lebih kecil atau ke subpohon kanan jika nilainya lebih besar dari simpul induk. Untuk pencarian, fungsi searchByData akan menelusuri tree dan menampilkan informasi lengkap berupa nilai data, parent, sibling, serta child kiri dan kanannya. Selain itu, terdapat prosedur preOrder, inOrder, dan postOrder untuk menampilkan isi tree berdasarkan urutan penelusurannya, fungsi mostLeft dan mostRight untuk mencari nilai terkecil dan terbesar, serta deleteNode yang menangani penghapusan simpul baik pada kondisi leaf, memiliki satu anak, maupun dua anak menggunakan nilai penerus (successor). Terakhir, disediakan fungsi rekursif deleteTree, size, dan height untuk menghapus seluruh simpul, menghitung total jumlah simpul, serta mengetahui tinggi tree.

### 3. main.cpp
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
#### penjelasan guided 3
Pada file main.cpp, dibuat program utama berbasis menu interaktif untuk menguji seluruh operasi pada Binary Search Tree. Program dimulai dengan menginisialisasi tree kosong menggunakan createTree(tree), kemudian menampilkan daftar pilihan menu secara berulang menggunakan perulangan do-while dan percabangan switch-case hingga pengguna memilih angka 0 untuk keluar. Di dalam menu tersebut, pengguna dapat memasukkan data baru menggunakan insertNode, menghapus simpul tertentu dengan deleteNode, mencari data beserta detail relasinya melalui searchByData, serta menampilkan isi tree secara preOrder, inOrder, dan postOrder. Selain itu, program juga menyediakan fitur untuk menghitung jumlah simpul (size), mengetahui tinggi tree (height), mencari nilai terbesar (mostRight) dan terkecil (mostLeft), serta menghapus seluruh isi tree menggunakan deleteTree dengan pengecekan isEmpty terlebih dahulu agar tidak terjadi kesalahan saat tree masih kosong.

## Unguided 1

### 1. bstree soal 1
```C++
bstree.h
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
void InOrder(address root);

#endif

---------------------------------------------------------------------------------------------------------------------------------------

bstree.cpp
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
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
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

--------------------------------------------------------------------------------------------------------------------------------------

#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    return 0;
}
```

#### Output Unguided 1 :

##### Output 1
![Output Unguided 1](https://github.com/hilmannnnn22/109082500027_Hilman-Aniq-Almunawa/blob/af9568385fae0990d3b557627316e0f380b9ef58/Semester%203/Week%2011%20%26%2012%20-%20Modul%2010/Unguided%201/Output-1.png)

#### penjelasan unguided 1 
Pada program Binary Search Tree (BST) menggunakan Linked List, dibuat struktur Node di dalam file bstree.h yang menyimpan data info bertipe integer serta pointer left dan right untuk menunjuk ke anak kiri dan kanan. Pada file bstree.cpp, fungsi alokasi digunakan untuk memesan memori node baru, sedangkan prosedur insertNode digunakan untuk menambahkan data secara rekursif sesuai aturan BST, yaitu nilai yang lebih kecil ditempatkan di cabang kiri, nilai yang lebih besar ditempatkan di cabang kanan, dan nilai duplikat diabaikan. Fungsi findNode digunakan untuk mencari keberadaan suatu data di dalam pohon, sementara prosedur printInorder dan InOrder digunakan untuk menampilkan seluruh isi pohon secara terurut dari kecil ke besar. Pada program utama main.cpp, variabel root diinisialisasi bernilai Nil sebagai tanda pohon masih kosong, kemudian dimasukkan deretan angka 1, 2, 6, 4, 5, 3, 6, dan 7 menggunakan prosedur insertNode. Dari hasil program, terlihat bahwa angka 6 yang dimasukkan dua kali hanya tersimpan satu kali dan prosedur InOrder mencetak seluruh elemen secara terurut menjadi

### 2. bstree soal 2
```C++
bstree.h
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
void InOrder(address root);

// source code untuk menjawab soal no 2
int hitungJumlahNode(address root);
int hitungNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);

#endif

-------------------------------------------------------------------------------------------------------------------------------------

bstree.cpp
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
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
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

// source code untuk menjawab soal no 2
int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungNode(address root) {
    return hitungJumlahNode(root);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int total = start + root->info;
    total = hitungTotalInfo(root->left, total);
    total = hitungTotalInfo(root->right, total);
    return total;
}

int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int leftDepth = hitungKedalaman(root->left, start + 1);
    int rightDepth = hitungKedalaman(root->right, start + 1);
    return (leftDepth > rightDepth) ? leftDepth : rightDepth;
}

-------------------------------------------------------------------------------------------------------------------------------------

main.cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    cout << "\n";
    // source code untuk menjawab soal no 2
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungNode(root) << endl;
    cout << "total : " << hitungTotal(root) << endl;
    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Output Unguided 2](https://github.com/hilmannnnn22/109082500027_Hilman-Aniq-Almunawa/blob/af9568385fae0990d3b557627316e0f380b9ef58/Semester%203/Week%2011%20%26%2012%20-%20Modul%2010/Unguided%202/Output-1.png)

#### penjelasan unguided 2
Pada program lanjutan Binary Search Tree ini, ditambahkan tiga fungsi rekursif di dalam file bstree.h dan bstree.cpp untuk menghitung properti pohon, yaitu hitungJumlahNode (beserta fungsi pemanggilnya hitungNode), hitungTotalInfo (beserta hitungTotal), dan hitungKedalaman. Fungsi hitungJumlahNode bekerja dengan menelusuri seluruh cabang kiri dan kanan secara rekursif lalu menjumlahkan setiap node yang dikunjungi sehingga menghasilkan total 7 node. Fungsi hitungTotalInfo menghitung akumulasi nilai info dari seluruh node dimulai dari nilai awal start bernilai 0 hingga menghasilkan total 28, sedangkan hitungKedalaman menelusuri lintasan terdalam pada subtree kiri dan kanan lalu membandingkannya untuk mendapatkan tinggi maksimal pohon yaitu 5. Pada program utama main.cpp, setelah seluruh data dimasukkan dan dicetak secara terurut menggunakan InOrder, ketiga fungsi tersebut dipanggil untuk menampilkan kedalaman, jumlah node, dan total keseluruhan nilai info yang tersimpan di dalam pohon.

### 3. bstree soal 3
```C++
bstree.h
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
void InOrder(address root);
// source code untuk menjawab soal no 3
void printPreOrder(address root);
void PreOrder(address root);
void printPostOrder(address root);
void PostOrder(address root);

#endif

---------------------------------------------------------------------------------------------------------------------------------------

bstree.cpp
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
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
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

// source code untuk menjawab soal no 3
void printPreOrder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void PreOrder(address root) {
    printPreOrder(root);
}

void printPostOrder(address root) {
    if (root != Nil) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << root->info << " - ";
    }
}

void PostOrder(address root) {
    printPostOrder(root);
}

---------------------------------------------------------------------------------------------------------------------------------------

main.cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    // source code untuk menjawab soal no 3
    cout << "Pre-order  : ";
    PreOrder(root);
    cout << endl;

    cout << "Post-order : ";
    PostOrder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Output Unguided 3](https://github.com/hilmannnnn22/109082500027_Hilman-Aniq-Almunawa/blob/af9568385fae0990d3b557627316e0f380b9ef58/Semester%203/Week%2011%20%26%2012%20-%20Modul%2010/Unguided%203/Output-1.png)

#### penjelasan unguided 3
Pada program Binary Search Tree ini, ditambahkan prosedur penelusuran pohon secara Pre-Order dan Post-Order di dalam file bstree.h dan bstree.cpp, yaitu printPreOrder (beserta PreOrder) dan printPostOrder (beserta PostOrder). Prosedur printPreOrder bekerja dengan mencetak nilai node saat ini terlebih dahulu sebelum menelusuri subtree kiri dan kanan secara rekursif, sedangkan printPostOrder menelusuri seluruh subtree kiri dan kanan terlebih dahulu lalu mencetak nilai node saat ini di bagian akhir. Pada program utama main.cpp, data dimasukkan secara berurutan mulai dari 6, 4, 7, 2, 5, 1, hingga 3 untuk membentuk struktur pohon sesuai ilustrasi pada modul, kemudian kedua prosedur traversal dipanggil sehingga menghasilkan urutan Pre-order 6 - 4 - 2 - 1 - 3 - 5 - 7 -  dan urutan Post-order 1 - 3 - 2 - 5 - 4 - 7 - 6 - .

## Kesimpulan
Berdasarkan praktikum Modul 10 tentang Tree, dapat disimpulkan bahwa Tree merupakan struktur data non-linear yang tersusun secara hierarkis dengan satu node utama sebagai akar (root) serta cabang-cabang yang saling terhubung tanpa membentuk sirkuit. Dalam praktikum ini, dipelajari penerapan fungsi rekursif dalam mengelola struktur Binary Search Tree (BST), di mana setiap data baru disisipkan secara terurut dengan aturan nilai yang lebih kecil ditempatkan pada cabang kiri dan nilai yang lebih besar ditempatkan pada cabang kanan. Selain operasi penyisipan dan pencarian data, fungsi rekursif juga memudahkan perhitungan properti pohon seperti menghitung jumlah node, total keseluruhan nilai info, serta kedalaman maksimal pohon. Dipelajari juga tiga metode penelusuran (traversal) pada Binary Tree, yaitu Pre-order, In-order, dan Post-order, yang masing-masing menghasilkan urutan pembacaan node yang berbeda sesuai posisi kunjungan akarnya. Dari praktikum ini, saya menjadi lebih memahami cara kerja struktur data pohon dan bagaimana konsep rekursif mempermudah penelusuran maupun pengolahan data di dalamnya.

## Referensi
[1] Modul 10. (t.t.). Tree (Bagian Pertama) (hlm. 77–89). Modul Praktikum Struktur Data, Telkom University.

[2] Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to Algorithms (3rd ed.). MIT Press.

[3] Septian, H., Suhartini, I., Pertrio, I., & Jihad, L. A. (2021). Implementasi Struktur Data Tree pada Game Pacman dengan C. Jurnal Ilmiah Digital of Information Technology, 11(2), 122–128.