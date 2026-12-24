#include "inventory.h"

Kategori* head = nullptr;
LogNode* depanLog = nullptr;
LogNode* belakangLog = nullptr;

void tambahKategori(const string& nama, const string& label) {
    Kategori* k = new Kategori{nama, label, "", nullptr, nullptr};
    if (!head) { head = k; return; }
    Kategori* p = head;
    while (p->next) p = p->next;
    p->next = k;
}

Kategori* cariKategori(const string& nama) {
    for (Kategori* k = head; k; k = k->next)
        if (k->nama == nama) return k;
    return nullptr;
}

Item* cariItemDiKategori(Kategori* k, const string& nama) {
    for (Item* i = k->itemHead; i; i = i->next)
        if (i->nama == nama) return i;
    return nullptr;
}

int totalBerat() {
    int total = 0;
    for (Kategori* k = head; k; k = k->next)
        for (Item* i = k->itemHead; i; i = i->next)
            total += i->berat;
    return total;
}

void tambahItem(Kategori* k, const string& nama, int stat, int berat) {
    if (cariItemDiKategori(k, nama)) {
        cout << "Item '" << nama << "' sudah ada di kategori " << k->nama << ".\n";
        return;
    }
    if (totalBerat() + berat > MAX_BERAT) {
        cout << "gagal inventory penuh." << totalBerat()
             << "/" << MAX_BERAT << ", item butuh " << berat << ".\n";
        return;
    }
    Item* n = new Item{nama, stat, 1, berat, nullptr};
    if (!k->itemHead) k->itemHead = n;
    else {
        Item* p = k->itemHead;
        while (p->next) p = p->next;
        p->next = n;
    }
    cout << "[+] " << nama << " ditambahkan ke " << k->nama
         << " (" << k->statLabel << " " << stat << ", berat " << berat << ").\n";
    enqueueLog("Tambah " + nama + " ke " + k->nama);
}

void hapusItem(Kategori* k, const string& nama) {
    Item* prev = nullptr;
    Item* cur = k->itemHead;
    while (cur && cur->nama != nama) { prev = cur; cur = cur->next; }
    if (!cur) { cout << "[!] Item tidak ditemukan.\n"; return; }
    if (prev) prev->next = cur->next;
    else k->itemHead = cur->next;
    if (k->equippedName == nama) {
        k->equippedName = "";
        cout << "Item sedang dipakai, Terlepas\n";
    }
    cout << "[-] " << nama << " dihapus dari " << k->nama << ".\n";
    enqueueLog("Hapus " + nama + " dari " + k->nama);
    delete cur;
}

void upgradeItem(Item* it, const string& label) {
    int statLama = it->stat, lvLama = it->level;
    it->level++;
    it->stat += it->stat / 5 + 2;
    cout << "Upgrade " << it->nama << ":\n"
         << "Level  : " << lvLama << " -> " << it->level << "\n"
         << "    " << label << " : " << statLama << " -> " << it->stat << "\n";
    enqueueLog("Upgrade " + it->nama + " ke Lv " + to_string(it->level));
}

void equipItem(Kategori* k, const string& nama) {
    Item* it = cariItemDiKategori(k, nama);
    if (!it) { cout << "[!] Item tidak ditemukan.\n"; return; }
    if (k->nama == "Consumable") {
        cout << " Consumable tidak bisa dipakai.\n";
        return;
    }
    if (k->equippedName == nama) { cout << "[!] Item sudah dipakai.\n"; return; }
    k->equippedName = nama;
    cout << "[E] " << nama << " dipakai di slot " << k->nama << ".\n";
    enqueueLog("Equip " + nama + " di " + k->nama);
}

void cariItem(const string& nama) {
    bool ketemu = false;
    for (Kategori* k = head; k; k = k->next) {
        Item* it = cariItemDiKategori(k, nama);
        if (it) {
            cout << "Ditemukan di " << k->nama << ": " << it->nama
                 << " | Lv " << it->level << " | " << k->statLabel << " " << it->stat
                 << " | Berat " << it->berat
                 << (k->equippedName == it->nama ? " | (dipakai)" : "") << "\n";
            ketemu = true;
        }
    }
    if (!ketemu) cout << "Item '" << nama << "' tidak ada di inventory.\n";
    enqueueLog("Cari " + nama);
}

void tampilInventory() {
    cout << "INVENTORY (" << totalBerat() << "/" << MAX_BERAT << ")\n";
    for (Kategori* k = head; k; k = k->next) {
        cout << "[" << k->nama << "]  Dipakai: "
             << (k->equippedName.empty() ? "-" : k->equippedName) << "\n";
        if (!k->itemHead) cout << "   (kosong)\n";
        int no = 1;
        for (Item* i = k->itemHead; i; i = i->next) {
            cout << "   " << no++ << ". " << i->nama << " | Lv " << i->level
                 << " | " << k->statLabel << " " << i->stat
                 << " | " << i->berat << "\n";
        }
    }
}

string bacaTeks(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int bacaAngka(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return stoi(s);
}

Kategori* pilihKategori() {
    cout << "Kategori: ";
    for (Kategori* k = head; k; k = k->next) cout << k->nama << (k->next ? " / " : "\n");
    string nama = bacaTeks("Nama kategori: ");
    Kategori* k = cariKategori(nama);
    if (!k) cout << "[!] Kategori tidak valid.\n";
    return k;
}

void isiInventoryAwal() {
    tambahKategori("Senjata", "Damage");
    tambahKategori("Armor", "Defense");
    tambahKategori("Consumable", "Heal");
    tambahItem(cariKategori("Senjata"), "Pedang", 20, 10);
    tambahItem(cariKategori("Senjata"), "Panah", 15, 6);
    tambahItem(cariKategori("Armor"), "BajuBesi", 12, 15);
    tambahItem(cariKategori("Consumable"), "Potion", 30, 1);
}
void enqueueLog(const string& aktivitas) {
    LogNode* baru = new LogNode{aktivitas, nullptr};
    if (!depanLog) depanLog = belakangLog = baru;
    else {
        belakangLog->next = baru;
        belakangLog = baru;
    }
}

void tampilLog() {
    if (!depanLog) { cout << "Log kosong.\n"; return; }
    cout << "Log\n";
    int no = 1;
    for (LogNode* p = depanLog; p; p = p->next)
        cout << no++ << ". " << p->aktivitas << "\n";
}
