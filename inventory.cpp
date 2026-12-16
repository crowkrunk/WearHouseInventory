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

addrBarang AlokasiBarang(string id, string nama, int stok, double harga) {
    addrBarang P = new BarangNode;
    P->idBarang = id;
    P->namaBarang = nama;
    P->stok = stok;
    P->harga = harga;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

addrBarang InsertBST(addrBarang root, string id, string nama, int stok, double harga) {
    if (root == nullptr) {
        return AlokasiBarang(id, nama, stok, harga);
    }
    if (id < root->idBarang) {
        root->left = InsertBST(root->left, id, nama, stok, harga);
    } else if (id > root->idBarang) {
        root->right = InsertBST(root->right, id, nama, stok, harga);
    }
    return root;
}

addrBarang SearchBST(addrBarang root, string id) {
    if (root == nullptr || root->idBarang == id) {
        return root;
    }
    if (id < root->idBarang) {
        return SearchBST(root->left, id);
    }
    return SearchBST(root->right, id);
}

addrBarang FindBarangGlobal(addrKategori headKategori, string idBarang) {
    addrKategori K = headKategori;
    while (K != nullptr) {
        addrBarang hasil = SearchBST(K->rootBarang, idBarang);
        if (hasil != nullptr) {
            return hasil;
        }
        K = K->nextKategori;
    }
    return nullptr;
}

void InOrderTraversal(addrBarang root) {
    if (root != nullptr) {
        InOrderTraversal(root->left);
        cout << "  " << root->idBarang << " | " << root->namaBarang
             << " | stok: " << root->stok << " | harga: " << root->harga << endl;
        InOrderTraversal(root->right);
    }
}
static addrBarang ambilTerkecil(addrBarang &root) {
    if (root->left == nullptr) {
        addrBarang n = root;
        root = root->right;
        return n;
    }
    return ambilTerkecil(root->left);
}

addrBarang DeleteBST(addrBarang root, string id) {
    if (root == nullptr) {
        return nullptr;
    }
    if (id < root->idBarang) {
        root->left = DeleteBST(root->left, id);
    } else if (id > root->idBarang) {
        root->right = DeleteBST(root->right, id);
    } else {
        if (root->left == nullptr) {
            addrBarang tmp = root->right;
            delete root;
            return tmp;
        } else if (root->right == nullptr) {
            addrBarang tmp = root->left;
            delete root;
            return tmp;
        } else {
            addrBarang succ = ambilTerkecil(root->right);
            succ->left = root->left;
            succ->right = root->right;
            delete root;
            return succ;
        }
    }
    return root;
}

void CreateOrderList(addrOrder &head) {
    head = nullptr;
}

addrOrder AlokasiOrder(string idOrder, string namaPemesan, addrBarang targetBarang, int jumlah) {
    addrOrder P = new OrderNode;
    P->idOrder = idOrder;
    P->namaPemesan = namaPemesan;
    P->targetBarang = targetBarang;
    P->jumlah = jumlah;
    P->next = nullptr;
    return P;
}

bool InsertOrder(addrOrder &headOrder, addrKategori headKategori, string idOrder, string namaPemesan, string idBarang, int jumlah) {
    addrBarang target = FindBarangGlobal(headKategori, idBarang);
    if (target == nullptr || jumlah <= 0) {
        return false;
    }
    addrOrder baru = AlokasiOrder(idOrder, namaPemesan, target, jumlah);
    if (headOrder == nullptr) {
        headOrder = baru;
    } else {
        addrOrder last = headOrder;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = baru;
    }
    return true;
}

static void cetakOrder(addrOrder P, int nomor) {
    cout << nomor << ". " << P->idOrder << " | " << P->namaPemesan << " | "
         << P->targetBarang->namaBarang << " x" << P->jumlah << endl;
}

void PrintAllOrders(addrOrder head) {
    if (head == nullptr) {
        cout << "Belum ada order." << endl;
        return;
    }
    int nomor = 1;
    for (addrOrder P = head; P != nullptr; P = P->next) {
        cetakOrder(P, nomor++);
    }
}

void PrintOrderByCustomer(addrOrder head, string namaPemesan) {
    int nomor = 1;
    for (addrOrder P = head; P != nullptr; P = P->next) {
        if (P->namaPemesan == namaPemesan) {
            cetakOrder(P, nomor++);
        }
    }
    if (nomor == 1) {
        cout << "Tidak ada order atas nama " << namaPemesan << "." << endl;
    }
}

int CountOrdersByCustomer(addrOrder head, string namaPemesan) {
    int jumlah = 0;
    for (addrOrder P = head; P != nullptr; P = P->next) {
        if (P->namaPemesan == namaPemesan) {
            jumlah++;
        }
    }
    return jumlah;
}

void CreatePriorityQueue(addrPriority &root) {
    root = nullptr;
}

addrPriority AlokasiPriority(string idOrder, string namaPemesan, addrBarang targetBarang, int jumlah, int prioritas) {
    addrPriority P = new PriorityNode;
    P->idOrder = idOrder;
    P->namaPemesan = namaPemesan;
    P->targetBarang = targetBarang;
    P->jumlah = jumlah;
    P->prioritas = prioritas;
    P->leftChild = nullptr;
    P->rightChild = nullptr;
    return P;
}

static void sisipPriority(addrPriority &root, addrPriority baru) {
    if (root == nullptr) {
        root = baru;
    } else if (baru->prioritas < root->prioritas) {
        sisipPriority(root->leftChild, baru);
    } else {
        sisipPriority(root->rightChild, baru);
    }
}

bool InsertPriority(addrPriority &rootPriority, addrKategori headKategori, string idOrder, string namaPemesan, string idBarang, int jumlah, int prioritas) {
    addrBarang target = FindBarangGlobal(headKategori, idBarang);
    if (target == nullptr || jumlah <= 0) {
        return false;
    }
    sisipPriority(rootPriority, AlokasiPriority(idOrder, namaPemesan, target, jumlah, prioritas));
    return true;
}

addrPriority DeleteMinPriority(addrPriority &root) {
    if (root == nullptr) {
        return nullptr;
    }
    if (root->leftChild == nullptr) {
        addrPriority minNode = root;
        root = root->rightChild;
        minNode->rightChild = nullptr;
        return minNode;
    }
    return DeleteMinPriority(root->leftChild);
}

void FulfillNextPriorityOrder(addrPriority &rootPriority) {
    addrPriority P = DeleteMinPriority(rootPriority);
    if (P == nullptr) {
        cout << "Priority queue kosong." << endl;
        return;
    }
    cout << "Memproses order " << P->idOrder << " (prioritas " << P->prioritas << ") atas nama "
         << P->namaPemesan << endl;
    if (P->targetBarang->stok >= P->jumlah) {
        P->targetBarang->stok -= P->jumlah;
        cout << "Berhasil! " << P->targetBarang->namaBarang << " berkurang " << P->jumlah
             << ", sisa stok " << P->targetBarang->stok << endl;
    } else {
        cout << "Gagal! Stok " << P->targetBarang->namaBarang << " hanya " << P->targetBarang->stok
             << ", dibutuhkan " << P->jumlah << endl;
    }
    delete P;
}

static void cetakPriority(addrPriority root, int &nomor) {
    if (root != nullptr) {
        cetakPriority(root->leftChild, nomor);
        cout << nomor++ << ". [P" << root->prioritas << "] " << root->idOrder << " | "
             << root->namaPemesan << " | " << root->targetBarang->namaBarang << " x" << root->jumlah << endl;
        cetakPriority(root->rightChild, nomor);
    }
}

void PrintPriorityQueue(addrPriority root) {
    if (root == nullptr) {
        cout << "Priority queue kosong." << endl;
        return;
    }
    int nomor = 1;
    cetakPriority(root, nomor);
}

int GetPrioritySize(addrPriority root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + GetPrioritySize(root->leftChild) + GetPrioritySize(root->rightChild);
}