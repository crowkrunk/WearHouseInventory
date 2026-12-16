#include "Inventory.h"
#include <iostream>

static void clearBarangBST(addrBarang &root) {
    if (root != nullptr) {
        clearBarangBST(root->left);
        clearBarangBST(root->right);
        delete root;
        root = nullptr;
    }
}

void CreateListKategori(addrKategori &head) {
    head = nullptr;
}

addrKategori AlokasiKategori(string namaKategori) {
    addrKategori P = new KategoriNode;
    P->namaKategori = namaKategori;
    P->jumlahSKU = 0;
    P->rootBarang = nullptr;
    P->nextKategori = nullptr;
    return P;
}

void InsertKategori(addrKategori &head, string namaKategori) {
    // Check if the category already exists
    addrKategori curr = head;
    while (curr != nullptr) {
        if (curr->namaKategori == namaKategori) {
            cout << "Kategori \"" << namaKategori << "\" sudah ada." << endl;
            return;
        }
        curr = curr->nextKategori;
    }

    addrKategori newNode = AlokasiKategori(namaKategori);

    if (head == nullptr) {
        head = newNode;
    } else {
        addrKategori last = head;
        while (last->nextKategori != nullptr) {
            last = last->nextKategori;
        }
        last->nextKategori = newNode;
    }
}

void DeleteKategori(addrKategori &head, string namaKategori) {
    if (head == nullptr) {
        cout << "List kategori kosong." << endl;
        return;
    }

    addrKategori curr = head;
    addrKategori prev = nullptr;

    while (curr != nullptr && curr->namaKategori != namaKategori) {
        prev = curr;
        curr = curr->nextKategori;
    }

    if (curr == nullptr) {
        cout << "Kategori \"" << namaKategori << "\" tidak ditemukan." << endl;
        return;
    }

    // Unlink the node from the singly linked list
    if (prev == nullptr) {
        head = curr->nextKategori;
    } else {
        prev->nextKategori = curr->nextKategori;
    }

    // Deallocate the nested BST of products before deleting the category
    clearBarangBST(curr->rootBarang);
    delete curr;
    cout << "Kategori \"" << namaKategori << "\" berhasil dihapus." << endl;
}

void PrintZona(addrKategori head) {
    if (head == nullptr) {
        cout << "Belum ada zona kategori terdaftar." << endl;
        return;
    }

    addrKategori curr = head;
    int nomor = 1;
    cout << "=== Daftar Zona Kategori ===" << endl;
    while (curr != nullptr) {
        cout << nomor << ". " << curr->namaKategori
             << " (Jumlah SKU: " << curr->jumlahSKU << ")" << endl;
        curr = curr->nextKategori;
        nomor++;
    }
}