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
