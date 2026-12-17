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

static int orderCounter = 0; // auto-incrementing timestamp for FIFO tie-breaking

void CreateOrderList(addrOrder &headOrder) {
    headOrder = nullptr;
    orderCounter = 0;
}

addrOrder AlokasiOrder(string idOrder, string namaPemesan, addrBarang targetBarang, int jumlah, int prioritas) {
    addrOrder P = new OrderNode;
    P->idOrder = idOrder;
    P->namaPemesan = namaPemesan;
    P->targetBarang = targetBarang;
    P->jumlah = jumlah;
    P->prioritas = prioritas;
    P->status = "pending";
    P->waktuMasuk = ++orderCounter;
    P->leftChild = nullptr;
    P->rightChild = nullptr;
    P->next = nullptr;
    return P;
}

// Insert into the combined structure: maintains BST by (prioritas, waktuMasuk)
// and also links into the FIFO linked list for linear traversal.
static void sisipOrder(addrOrder &root, addrOrder baru) {
    if (root == nullptr) {
        root = baru;
        return;
    }
    // BST insert: lower prioritas first; if tied, earlier waktuMasuk first
    if (baru->prioritas < root->prioritas ||
        (baru->prioritas == root->prioritas && baru->waktuMasuk < root->waktuMasuk)) {
        sisipOrder(root->leftChild, baru);
    } else {
        sisipOrder(root->rightChild, baru);
    }
}

bool InsertOrder(addrOrder &headOrder, addrKategori headKategori, string idOrder,
                 string namaPemesan, string idBarang, int jumlah, int prioritas) {
    addrBarang target = FindBarangGlobal(headKategori, idBarang);
    if (target == nullptr || jumlah <= 0) {
        return false;
    }
    addrOrder baru = AlokasiOrder(idOrder, namaPemesan, target, jumlah, prioritas);
    sisipOrder(headOrder, baru);
    return true;
}

// Remove the minimum-priority node from the BST, and also unlink it from the linked list.
static void unlinkFromList(addrOrder &head, addrOrder node) {
    if (head == nullptr) return;
    if (head == node) {
        head = head->next;
        return;
    }
    addrOrder prev = head;
    while (prev->next != nullptr && prev->next != node) {
        prev = prev->next;
    }
    if (prev->next == node) {
        prev->next = node->next;
        node->next = nullptr;
    }
}

addrOrder DeleteMinPriority(addrOrder &headOrder) {
    if (headOrder == nullptr) {
        return nullptr;
    }
    // Find min in BST (leftmost node)
    addrOrder curr = headOrder;
    addrOrder parent = nullptr;
    while (curr->leftChild != nullptr) {
        parent = curr;
        curr = curr->leftChild;
    }

    // Remove from BST
    if (parent == nullptr) {
        // Root is the min
        headOrder = headOrder->rightChild;
    } else {
        parent->leftChild = curr->rightChild;
    }

    // Unlink from FIFO linked list
    unlinkFromList(headOrder, curr);

    curr->leftChild = nullptr;
    curr->rightChild = nullptr;
    curr->next = nullptr;
    return curr;
}

// Full fulfillment: delete from priority order, deduct stock, and log to history.
void FulfillNextPriorityOrder(addrOrder &headOrder, addrOrderHistory &history, addrKategori headKategori) {
    addrOrder P = DeleteMinPriority(headOrder);
    if (P == nullptr) {
        cout << "Order & priority queue kosong." << endl;
        return;
    }

    cout << "Memproses order " << P->idOrder << " (prioritas " << P->prioritas
         << ") atas nama " << P->namaPemesan << endl;

    if (P->targetBarang->stok >= P->jumlah) {
        P->targetBarang->stok -= P->jumlah;
        cout << "Berhasil! " << P->targetBarang->namaBarang << " berkurang " << P->jumlah
             << ", sisa stok " << P->targetBarang->stok << endl;

        // Log to OrderHistory
        InsertHistory(history, P->idOrder, P->namaPemesan,
                      P->targetBarang->namaBarang, P->jumlah,
                      P->targetBarang->harga * P->jumlah,
                      P->prioritas, "fulfilled", orderCounter);
        P->status = "fulfilled";
    } else {
        cout << "Gagal! Stok " << P->targetBarang->namaBarang << " hanya "
             << P->targetBarang->stok << ", dibutuhkan " << P->jumlah << endl;

        // Log to OrderHistory even on failure
        InsertHistory(history, P->idOrder, P->namaPemesan,
                      P->targetBarang->namaBarang, P->jumlah,
                      P->targetBarang->harga * P->jumlah,
                      P->prioritas, "cancelled", orderCounter);
        P->status = "cancelled";
    }

    delete P;
}

// Cancel an order by ID: remove from both BST and linked list, log to history.
void CancelOrder(addrOrder &headOrder, addrOrderHistory &history, string idOrder) {
    // Search in both BST and linked list
    addrOrder curr = headOrder;
    addrOrder prev = nullptr;

    // Search in BST
    addrOrder bstPrev = nullptr;
    addrOrder bstCurr = headOrder;
    while (bstCurr != nullptr && bstCurr->idOrder != idOrder) {
        bstPrev = bstCurr;
        if (idOrder < bstCurr->idOrder) {
            bstCurr = bstCurr->leftChild;
        } else {
            bstCurr = bstCurr->rightChild;
        }
    }

    if (bstCurr == nullptr) {
        cout << "Order " << idOrder << " tidak ditemukan." << endl;
        return;
    }

    // Remove from BST
    if (bstPrev == nullptr) {
        headOrder = headOrder->rightChild;
    } else {
        bstPrev->leftChild = bstCurr->rightChild;
    }

    // Unlink from FIFO list
    unlinkFromList(headOrder, bstCurr);

    // Log to history
    InsertHistory(history, bstCurr->idOrder, bstCurr->namaPemesan,
                  bstCurr->targetBarang->namaBarang, bstCurr->jumlah,
                  bstCurr->targetBarang->harga * bstCurr->jumlah,
                  bstCurr->prioritas, "cancelled", orderCounter);
    bstCurr->status = "cancelled";

    cout << "Order " << idOrder << " dibatalkan dan dicatat dalam history." << endl;
    delete bstCurr;
}

static void cetakOrder(addrOrder P, int nomor) {
    cout << nomor << ". " << P->idOrder << " | " << P->namaPemesan << " | "
         << P->targetBarang->namaBarang << " x" << P->jumlah
         << " | Prioritas: " << P->prioritas
         << " | Status: " << P->status << endl;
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

int GetOrderSize(addrOrder head) {
    int cnt = 0;
    for (addrOrder P = head; P != nullptr; P = P->next) {
        cnt++;
    }
    return cnt;
}

// ========================
// ORDER HISTORY Operations
// ========================

void CreateOrderHistory(addrOrderHistory &headHistory) {
    headHistory = nullptr;
}

addrOrderHistory AlokasiHistory(string idOrder, string namaPemesan, string namaBarang,
                                 int jumlah, double totalHarga, int prioritas, string status, int waktuSelesai) {
    addrOrderHistory P = new OrderHistoryNode;
    P->idOrder = idOrder;
    P->namaPemesan = namaPemesan;
    P->namaBarang = namaBarang;
    P->jumlah = jumlah;
    P->totalHarga = totalHarga;
    P->prioritas = prioritas;
    P->status = status;
    P->waktuSelesai = waktuSelesai;
    P->prev = nullptr;
    P->next = nullptr;
    return P;
}

void InsertHistory(addrOrderHistory &headHistory, string idOrder, string namaPemesan,
                    string namaBarang, int jumlah, double totalHarga, int prioritas, string status, int waktuSelesai) {
    addrOrderHistory newNode = AlokasiHistory(idOrder, namaPemesan, namaBarang,
                                               jumlah, totalHarga, prioritas, status, waktuSelesai);
    if (headHistory == nullptr) {
        headHistory = newNode;
    } else {
        addrOrderHistory last = headHistory;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = newNode;
        newNode->prev = last;
    }
}

void DeleteHistory(addrOrderHistory &headHistory, string idOrder) {
    addrOrderHistory curr = headHistory;
    while (curr != nullptr && curr->idOrder != idOrder) {
        curr = curr->next;
    }
    if (curr == nullptr) {
        cout << "History order " << idOrder << " tidak ditemukan." << endl;
        return;
    }
    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    } else {
        headHistory = curr->next;
    }
    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    }
    cout << "History order " << idOrder << " berhasil dihapus." << endl;
    delete curr;
}

void PrintHistory(addrOrderHistory headHistory) {
    if (headHistory == nullptr) {
        cout << "Belum ada riwayat order." << endl;
        return;
    }

    int nomor = 1;
    addrOrderHistory curr = headHistory;
    cout << "=== Riwayat Order ===" << endl;
    while (curr != nullptr) {
        cout << nomor << ". " << curr->idOrder << " | " << curr->namaPemesan << " | "
             << curr->namaBarang << " x" << curr->jumlah << " | Rp" << curr->totalHarga
             << " | Prioritas: " << curr->prioritas
             << " | Status: " << curr->status
             << " | Selesai: #" << curr->waktuSelesai << endl;
        curr = curr->next;
        nomor++;
    }
}

void PrintHistoryByCustomer(addrOrderHistory headHistory, string namaPemesan) {
    int nomor = 1;
    addrOrderHistory curr = headHistory;
    bool found = false;
    cout << "=== Riwayat Order: " << namaPemesan << " ===" << endl;
    while (curr != nullptr) {
        if (curr->namaPemesan == namaPemesan) {
            cout << nomor << ". " << curr->idOrder << " | " << curr->namaBarang
                 << " x" << curr->jumlah << " | Rp" << curr->totalHarga
                 << " | Prioritas: " << curr->prioritas
                 << " | Status: " << curr->status << endl;
            found = true;
            nomor++;
        }
        curr = curr->next;
    }
    if (!found) {
        cout << "Tidak ada riwayat order atas nama " << namaPemesan << "." << endl;
    }
}

int CountFulfilledByCustomer(addrOrderHistory headHistory, string namaPemesan) {
    int jumlah = 0;
    addrOrderHistory curr = headHistory;
    while (curr != nullptr) {
        if (curr->namaPemesan == namaPemesan && curr->status == "fulfilled") {
            jumlah++;
        }
        curr = curr->next;
    }
    return jumlah;
}

int CountCancelledByCustomer(addrOrderHistory headHistory, string namaPemesan) {
    int jumlah = 0;
    addrOrderHistory curr = headHistory;
    while (curr != nullptr) {
        if (curr->namaPemesan == namaPemesan && curr->status == "cancelled") {
            jumlah++;
        }
        curr = curr->next;
    }
    return jumlah;
}