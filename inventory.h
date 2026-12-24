#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_BERAT = 50;

struct Item {
    string nama;
    int stat;
    int level;
    int berat;
    Item* next;
};

struct Kategori {
    string nama;
    string statLabel;
    string equippedName;
    Item* itemHead;
    Kategori* next;
};

struct LogNode {
    string aktivitas;
    LogNode* next;
};

extern LogNode* depanLog;
extern LogNode* belakangLog;
extern Kategori* head;

void tambahKategori(const string& nama, const string& label);
Kategori* cariKategori(const string& nama);
Item* cariItemDiKategori(Kategori* k, const string& nama);
int totalBerat();
void tambahItem(Kategori* k, const string& nama, int stat, int berat);
void hapusItem(Kategori* k, const string& nama);
void upgradeItem(Item* it, const string& label);
void equipItem(Kategori* k, const string& nama);
void cariItem(const string& nama);
void tampilInventory();
string bacaTeks(const string& prompt);
int bacaAngka(const string& prompt);
Kategori* pilihKategori();
void isiInventoryAwal();
void enqueueLog(const string& aktivitas);
void tampilLog();

#endif
