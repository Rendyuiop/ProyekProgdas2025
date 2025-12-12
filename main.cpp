/**
 * Project : Aplikasi Inventory Barang
 * File    : main.cpp
 * Deskripsi :
 *   Program sederhana untuk manajemen stok barang menggunakan konsep
 *   Object Oriented Programming (OOP) dan operasi file (File I/O).
 *
 *   Fitur:
 *   - Menambah barang
 *   - Mengedit nama/harga
 *   - Transaksi stok (tambah/kurang)
 *   - Menampilkan daftar barang
 *   - Menghapus barang
 *   - Menyimpan dan memuat data dari file
 */

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// =============================================
// Class Item
// =============================================
class Item {
private:
    int id;
    string name;
    int stock;
    double price;

public:
    Item(int id, const string &name, int stock, double price) {
        this->id = id;
        this->name = name;
        this->stock = stock;
        this->price = price;
    }

    // Getter
    int getId() const { return id; }
    string getName() const { return name; }
    int getStock() const { return stock; }
    double getPrice() const { return price; }

    // Setter
    void setName(const string &n) { name = n; }
    void setPrice(double p) { price = p; }

    // Update stok (bisa + atau -)
    void updateStock(int amount) {
        stock += amount;
    }

    // Format CSV untuk penyimpanan file
    string toFileString() const {
        return to_string(id) + "," + name + "," +
               to_string(stock) + "," + to_string(price);
    }
};


// =============================================
// Class InventoryManager
// =============================================
class InventoryManager {
private:
    vector<Item> items;
    string filename = "data_inventory.txt";

public:

    // Menambah barang baru
    void addItem(int id, const string &name, int stock, double price) {
        // Cek apakah ID sudah digunakan
        for (const auto &item : items) {
            if (item.getId() == id) {
                cout << "Error: ID barang sudah ada!\n";
                return;
            }
        }

        items.emplace_back(id, name, stock, price);
        cout << "Barang berhasil ditambahkan!\n";
    }

    // Menampilkan semua data barang
    void viewAllItems() {
        if (items.empty()) {
            cout << "Inventory kosong.\n";
            return;
        }

        cout << "\n================ DAFTAR BARANG ================\n";
        cout << left << setw(5) << "ID"
             << setw(20) << "Nama"
             << setw(10) << "Stok"
             << setw(15) << "Harga" << endl;
        cout << "-----------------------------------------------\n";

        for (const auto &item : items) {
            cout << left << setw(5)  << item.getId()
                 << setw(20) << item.getName()
                 << setw(10) << item.getStock()
                 << setw(15) << item.getPrice()
                 << endl;
        }

        cout << "================================================\n";
    }

    // Mengedit barang berdasarkan ID
    void editItem(int id) {
        for (auto &item : items) {
            if (item.getId() == id) {
                cout << "Barang ditemukan: " << item.getName() << endl;
                cout << "1. Ubah Nama\n";
                cout << "2. Ubah Harga\n";
                cout << "3. Transaksi Stok (Masuk/Keluar)\n";
                cout << "4. Batal\n";
                cout << "Pilih: ";

                int choice;
                cin >> choice;

                if (choice == 1) {
                    string n;
                    cout << "Nama baru: ";
                    cin.ignore();
                    getline(cin, n);
                    item.setName(n);

                } else if (choice == 2) {
                    double p;
                    cout << "Harga baru: ";
                    cin >> p;
                    item.setPrice(p);

                } else if (choice == 3) {
                    int qty;
                    cout << "Jumlah perubahan stok (positif = masuk, negatif = keluar): ";
                    cin >> qty;
                    item.updateStock(qty);
                }

                cout << "Data berhasil diperbarui.\n";
                return;
            }
        }

        cout << "ID barang tidak ditemukan.\n";
    }

    // Menghapus barang
    void deleteItem(int id) {
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i].getId() == id) {
                char confirm;
                cout << "Yakin hapus " << items[i].getName() << "? (y/n): ";
                cin >> confirm;

                if (confirm == 'y' || confirm == 'Y') {
                    items.erase(items.begin() + i);
                    cout << "Barang berhasil dihapus.\n";
                }
                return;
            }
        }

        cout << "ID barang tidak ditemukan.\n";
    }

    // Menyimpan data ke file
    void saveToFile() {
        ofstream outFile(filename);

        if (outFile.is_open()) {
            for (const auto &item : items) {
                outFile << item.toFileString() << endl;
            }
            outFile.close();
            cout << "Data berhasil disimpan ke file.\n";
        } else {
            cout << "Gagal membuka file.\n";
        }
    }

    // Memuat data dari file
    void loadFromFile() {
        ifstream inFile(filename);

        if (!inFile.is_open()) {
            cout << "File data belum ada. Akan dibuat saat menyimpan.\n";
            return;
        }

        items.clear();
        string line;

        while (getline(inFile, line)) {
            size_t p1 = line.find(',');
            size_t p2 = line.find(',', p1 + 1);
            size_t p3 = line.find(',', p2 + 1);

            if (p1 != string::npos && p2 != string::npos && p3 != string::npos) {
                int id = stoi(line.substr(0, p1));
                string name = line.substr(p1 + 1, p2 - p1 - 1);
                int stock = stoi(line.substr(p2 + 1, p3 - p2 - 1));
                double price = stod(line.substr(p3 + 1));

                items.emplace_back(id, name, stock, price);
            }
        }

        inFile.close();
        cout << "Data berhasil dimuat. (" << items.size() << " barang)\n";
    }
};


// =============================================
// Program Utama
// =============================================
int main() {
    InventoryManager app;
    int choice;

    // Load awal
    app.loadFromFile();

    do {
        cout << "\n=== SISTEM INVENTORY 2025 ===\n";
        cout << "1. Tambah Barang\n";
        cout << "2. Tampilkan Semua Barang\n";
        cout << "3. Edit / Transaksi Stok\n";
        cout << "4. Hapus Barang\n";
        cout << "5. Simpan Data ke File\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int id, stock;
                string name;
                double price;

                cout << "ID Barang: ";
                cin >> id;
                cout << "Nama Barang: ";
                cin.ignore();
                getline(cin, name);
                cout << "Stok Awal: ";
                cin >> stock;
                cout << "Harga Satuan: ";
                cin >> price;

                app.addItem(id, name, stock, price);
                break;
            }

            case 2:
                app.viewAllItems();
                break;

            case 3: {
                int id;
                cout << "Masukkan ID barang: ";
                cin >> id;
                app.editItem(id);
                break;
            }

            case 4: {
                int id;
                cout << "Masukkan ID barang: ";
                cin >> id;
                app.deleteItem(id);
                break;
            }

            case 5:
                app.saveToFile();
                break;

            case 0: {
                char s;
                cout << "Simpan sebelum keluar? (y/n): ";
                cin >> s;
                if (s == 'y' || s == 'Y') {
                    app.saveToFile();
                }
                cout << "Terima kasih!\n";
                break;
            }

            default:
                cout << "Pilihan tidak valid.\n";
        }

    } while (choice != 0);

    return 0;
}
