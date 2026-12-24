#include "inventory.h"

int main() {
    cout << "Inventory\n";
    isiInventoryAwal();

    int pilih;
    do {
        cout << "MENU\n"
             << "1. Cek inventory\n"
             << "2. Tambah item\n"
             << "3. Hapus item\n"
             << "4. Cari item\n"
             << "5. Upgrade item\n"
             << "6. Equip item\n"
             << "7. Lihat log\n"
             << "0. Keluar\n";
        pilih = bacaAngka("Pilih: ");

        if (pilih == 1) tampilInventory();
        else if (pilih == 2) {
            Kategori* k = pilihKategori();
            if (k) {
                string nama = bacaTeks("Nama item: ");
                int stat = bacaAngka("Stat (" + k->statLabel + "): ");
                int berat = bacaAngka("Berat (kg): ");
                tambahItem(k, nama, stat, berat);
            }
        }
        else if (pilih == 3) {
            Kategori* k = pilihKategori();
            if (k) hapusItem(k, bacaTeks("Nama item: "));
        }
        else if (pilih == 4) cariItem(bacaTeks("Nama item: "));
        else if (pilih == 5) {
            Kategori* k = pilihKategori();
            if (k) {
                Item* it = cariItemDiKategori(k, bacaTeks("Nama item: "));
                if (it) upgradeItem(it, k->statLabel);
                else cout << "[!] Item tidak ditemukan.\n";
            }
        }
        else if (pilih == 6) {
            Kategori* k = pilihKategori();
            if (k) equipItem(k, bacaTeks("Nama item: "));
        }
        else if (pilih == 7) tampilLog();
    } while (pilih != 0);

    return 0;
}
