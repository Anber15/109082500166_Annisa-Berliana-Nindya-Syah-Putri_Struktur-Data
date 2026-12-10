#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address baru = new Node;
    baru->info = x;
    baru->left = Nil;
    baru->right = Nil;

    return baru;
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
    while (root != Nil) {
        if (root->info == x) {
            return root;
        } else if (x < root->info) {
            root = root->left;
        } else {
            root = root->right;
        }
    }

    return Nil;
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}