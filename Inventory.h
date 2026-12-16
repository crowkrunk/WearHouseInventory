#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <iostream>
#include <string>

using namespace std;

struct BarangNode;
struct KategoriNode;
struct OrderNode;
struct PriorityNode;

typedef BarangNode* addrBarang;
typedef KategoriNode* addrKategori;
typedef OrderNode* addrOrder;
typedef PriorityNode* addrPriority;

struct KategoriNode {
    string namaKategori;
    int jumlahSKU;
    addrBarang rootBarang;
    addrKategori nextKategori;
};

struct BarangNode {
    string idBarang;
    string namaBarang;
    int stok;
    double harga;
    addrBarang left;
    addrBarang right;
};

struct OrderNode {
    string idOrder;
    string namaPemesan;
    addrBarang targetBarang;
    int jumlah;
    addrOrder next;
};

struct PriorityNode {
    string idOrder;
    string namaPemesan;
    addrBarang targetBarang;
    int jumlah;
    int prioritas;
    addrPriority leftChild;
    addrPriority rightChild;
};

void CreateListKategori(addrKategori &head);
addrKategori AlokasiKategori(string namaKategori);
void InsertKategori(addrKategori &head, string namaKategori);
void DeleteKategori(addrKategori &head, string namaKategori);
void PrintZona(addrKategori head);

addrBarang AlokasiBarang(string id, string nama, int stok, double harga);
addrBarang InsertBST(addrBarang root, string id, string nama, int stok, double harga);
addrBarang SearchBST(addrBarang root, string id);
addrBarang FindBarangGlobal(addrKategori headKategori, string idBarang); // Cross-category lookup
void InOrderTraversal(addrBarang root);
addrBarang DeleteBST(addrBarang root, string id);

void CreateOrderList(addrOrder &head);
addrOrder AlokasiOrder(string idOrder, string namaPemesan, addrBarang targetBarang, int jumlah);
bool InsertOrder(addrOrder &headOrder, addrKategori headKategori, string idOrder, string namaPemesan, string idBarang, int jumlah);
void PrintAllOrders(addrOrder head);
void PrintOrderByCustomer(addrOrder head, string namaPemesan);
int CountOrdersByCustomer(addrOrder head, string namaPemesan);

void CreatePriorityQueue(addrPriority &root);
addrPriority AlokasiPriority(string idOrder, string namaPemesan, addrBarang targetBarang, int jumlah, int prioritas);
bool InsertPriority(addrPriority &rootPriority, addrKategori headKategori, string idOrder, string namaPemesan, string idBarang, int jumlah, int prioritas);
addrPriority DeleteMinPriority(addrPriority &root);
void FulfillNextPriorityOrder(addrPriority &rootPriority); // Pops min & deducts stock
void PrintPriorityQueue(addrPriority root);
int GetPrioritySize(addrPriority root);

#endif
