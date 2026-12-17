#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <iostream>
#include <string>

using namespace std;

struct BarangNode;
struct KategoriNode;
struct OrderNode;
struct OrderHistoryNode;

typedef BarangNode* addrBarang;
typedef KategoriNode* addrKategori;
typedef OrderNode* addrOrder;
typedef OrderHistoryNode* addrOrderHistory;

// KATEGORI
struct KategoriNode {
    string namaKategori;
    int jumlahSKU;
    addrBarang rootBarang;
    addrKategori nextKategori;
};

// BARANG
struct BarangNode {
    string idBarang;
    string namaBarang;
    int stok;
    double harga;
    addrBarang left;
    addrBarang right;
};


// ORDER
struct OrderNode {
    string idOrder;
    string namaPemesan;
    addrBarang targetBarang;
    int jumlah;
    int prioritas;
    string status;
    int waktuMasuk;

    addrOrder leftChild;
    addrOrder rightChild;

    addrOrder next;
};


// ORDER HISTORY
struct OrderHistoryNode {
    string idOrder;
    string namaPemesan;
    string namaBarang;
    int jumlah;
    double totalHarga;
    int prioritas;
    string status;
    int waktuSelesai;

    addrOrderHistory prev;
    addrOrderHistory next;
};


// KATEGORI Operations
void CreateListKategori(addrKategori &head);
addrKategori AlokasiKategori(string namaKategori);
void InsertKategori(addrKategori &head, string namaKategori);
void DeleteKategori(addrKategori &head, string namaKategori);
void PrintZona(addrKategori head);

// BARANG Operations
addrBarang AlokasiBarang(string id, string nama, int stok, double harga);
addrBarang InsertBST(addrBarang root, string id, string nama, int stok, double harga);
addrBarang SearchBST(addrBarang root, string id);
addrBarang FindBarangGlobal(addrKategori headKategori, string idBarang);
void InOrderTraversal(addrBarang root);
addrBarang DeleteBST(addrBarang root, string id);

// ORDER Operations
void CreateOrderList(addrOrder &headOrder);
addrOrder AlokasiOrder(string idOrder, string namaPemesan, addrBarang targetBarang, int jumlah, int prioritas);
bool InsertOrder(addrOrder &headOrder, addrKategori headKategori, string idOrder,
                 string namaPemesan, string idBarang, int jumlah, int prioritas);
addrOrder DeleteMinPriority(addrOrder &headOrder);
void FulfillNextPriorityOrder(addrOrder &headOrder, addrOrderHistory &history, addrKategori headKategori);
void PrintAllOrders(addrOrder head);
void PrintOrderByCustomer(addrOrder head, string namaPemesan);
int CountOrdersByCustomer(addrOrder head, string namaPemesan);
int GetOrderSize(addrOrder head);
void CancelOrder(addrOrder &headOrder, addrOrderHistory &history, string idOrder);

// ORDER HISTORY Operations
void CreateOrderHistory(addrOrderHistory &headHistory);
addrOrderHistory AlokasiHistory(string idOrder, string namaPemesan, string namaBarang,
                                int jumlah, double totalHarga, int prioritas, string status, int waktuSelesai);
void InsertHistory(addrOrderHistory &headHistory, string idOrder, string namaPemesan,
                   string namaBarang, int jumlah, double totalHarga, int prioritas, string status, int waktuSelesai);
void DeleteHistory(addrOrderHistory &headHistory, string idOrder);
void PrintHistory(addrOrderHistory headHistory);
void PrintHistoryByCustomer(addrOrderHistory headHistory, string namaPemesan);
int CountFulfilledByCustomer(addrOrderHistory headHistory, string namaPemesan);
int CountCancelledByCustomer(addrOrderHistory headHistory, string namaPemesan);

#endif