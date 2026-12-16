#include <iostream>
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

// Add targetBarang pointer to OrderNode
struct OrderNode {
    string idOrder;
    string namaPemesan;
    addrBarang targetBarang;
    int jumlah;
    addrOrder next;
};

// Add targetBarang pointer to PriorityNode
struct PriorityNode {
    string idOrder;
    string namaPemesan;
    addrBarang targetBarang;
    int jumlah;
    int prioritas;
    addrPriority leftChild;
    addrPriority rightChild;
};


// PROTOTYPE 1: KATEGORI (MLL)
void CreateListKategori(addrKategori &head);
addrKategori AlokasiKategori(string namaKategori);
void InsertKategori(addrKategori &head, string namaKategori);
void DeleteKategori(addrKategori &head, string namaKategori);
void PrintZona(addrKategori head);

// PROTOTYPE 2: BARANG (BST)
addrBarang AlokasiBarang(string id, string nama, int stok, float harga);
addrBarang InsertBST(addrBarang root, string id, string nama, int stok, float harga);
addrBarang SearchBST(addrBarang root, string id);
void InOrderTraversal(addrBarang root);
addrBarang DeleteBST(addrBarang root, string id);

// PROTOTYPE 3: ORDER (MLL)
void CreateOrderList(addrOrder &head);
addrOrder AlokasiOrder(string idOrder, string namaPemesan, string idBarang, int jumlah);
void InsertOrder(addrOrder &head, string idOrder, string namaPemesan, string idBarang, int jumlah);
void PrintAllOrders(addrOrder head);
void PrintOrderByCustomer(addrOrder head, string namaPemesan);
void CountOrdersByCustomer(addrOrder head, string namaPemesan);

// PROTOTYPE 4: PRIORITY QUEUE (MIN-HEAP)
void CreatePriorityQueue(addrPriority &root);
addrPriority AlokasiPriority(string idOrder, string namaPemesan, string idBarang, int jumlah, int prioritas);
void InsertPriority(addrPriority &root, string idOrder, string namaPemesan, string idBarang, int jumlah, int prioritas);
addrPriority DeleteMinPriority(addrPriority &root);
void PrintPriorityQueue(addrPriority root);
int GetPrioritySize(addrPriority root);
