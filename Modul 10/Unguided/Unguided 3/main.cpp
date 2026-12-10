#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    int data[] = {6, 4, 7, 2, 5, 1, 3};
    int n = sizeof(data) / sizeof(data[0]);

    for (int i = 0; i < n; i++) {
        insertNode(root, data[i]);
    }

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}