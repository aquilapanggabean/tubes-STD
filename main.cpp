#include "turnamen.h"
#include <limits>

void loadDummyData(ListTurnamen &L)
{
    adrParent P1 = createParent("Valorant Champions", "Valorant", 5000000000LL);
    adrParent P2 = createParent("M-Series", "Mobile Legends", 3000000000LL);
    adrParent P3 = createParent("The International", "Dota 2", 4000000000LL);

    insertParent(L, P1);
    insertParent(L, P2);
    insertParent(L, P3);

    insertChild(P1, createChild("V01", "Sentinels", "Fnatic", "2-1", "Selesai"));
    insertChild(P1, createChild("V02", "Paper Rex", "DRX", "0-0", "Belum Main"));
    insertChild(P1, createChild("V03", "LOUD", "EDG", "2-0", "Selesai"));
    insertChild(P2, createChild("M01", "RRQ Hoshi", "ONIC", "3-2", "Selesai"));
    insertChild(P2, createChild("M02", "EVOS", "Alter Ego", "0-0", "Berlangsung"));
    insertChild(P2, createChild("M03", "Bigetron", "Geek Fam", "0-0", "Belum Main"));
    // P3 sengaja tanpa child -> uji pesan "Belum ada pertandingan"
}

static string input(const string &label)
{
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

static void menu()
{
    cout << "\n===== ESPORTS TOURNAMENT MANAGEMENT =====\n"
         << "1. Tambah turnamen\n"
         << "2. Tambah pertandingan\n"
         << "3. Cari turnamen\n"
         << "4. Cari pertandingan (seluruh turnamen)\n"
         << "5. Hapus pertandingan\n"
         << "6. Hapus turnamen\n"
         << "7. Tampilkan turnamen\n"
         << "8. Tampilkan pertandingan satu turnamen\n"
         << "9. Tampilkan semua (parent + child)\n"
         << "0. Keluar\n"
         << "Pilih: ";
}

int main()
{
    ListTurnamen L;
    createList(L);
    loadDummyData(L);

    int pilih = -1;
    while (pilih != 0)
    {
        menu();
        if (!(cin >> pilih))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilih = -1;
            cout << "Input tidak valid." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilih)
        {
        case 1:
        {
            string nama = input("Nama turnamen: ");
            if (findParent(L, nama) != nullptr)
            {
                cout << "Turnamen sudah ada." << endl;
                break;
            }
            string game = input("Game: ");
            long long prize = 0;
            cout << "Prize pool: ";
            cin >> prize;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            insertParent(L, createParent(nama, game, prize));
            cout << "Turnamen ditambahkan." << endl;
            break;
        }
        case 2:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
                break;
            }
            string id = input("ID match: ");
            adrParent owner;
            if (findChildAll(L, id, owner) != nullptr)
            {
                cout << "ID match sudah dipakai." << endl;
                break;
            }
            string a = input("Tim A: ");
            string b = input("Tim B: ");
            string skor = input("Skor: ");
            string status = input("Status: ");
            insertChild(P, createChild(id, a, b, skor, status));
            cout << "Pertandingan ditambahkan." << endl;
            break;
        }
        case 3:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            if (P == nullptr)
                cout << "Turnamen tidak ditemukan." << endl;
            else
            {
                cout << "Ditemukan: " << P->info.nama << " | " << P->info.game
                     << " | " << P->info.prizePool << endl;
                printChild(P);
            }
            break;
        }
        case 4:
        {
            adrParent owner;
            adrChild C = findChildAll(L, input("ID match: "), owner);
            if (C == nullptr)
                cout << "Pertandingan tidak ditemukan." << endl;
            else
                cout << "Ditemukan di turnamen " << owner->info.nama << ": "
                     << C->info.timA << " vs " << C->info.timB
                     << " | Skor: " << C->info.skor
                     << " | Status: " << C->info.status << endl;
            break;
        }
        case 5:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            if (P == nullptr)
            {
                cout << "Turnamen tidak ditemukan." << endl;
                break;
            }
            if (deleteChild(P, input("ID match: ")))
                cout << "Pertandingan dihapus." << endl;
            else
                cout << "Pertandingan tidak ditemukan / belum ada pertandingan." << endl;
            break;
        }
        case 6:
            if (deleteParent(L, input("Nama turnamen: ")))
                cout << "Turnamen beserta pertandingannya dihapus." << endl;
            else
                cout << "Turnamen tidak ditemukan / list kosong." << endl;
            break;
        case 7:
            printParent(L);
            break;
        case 8:
        {
            adrParent P = findParent(L, input("Nama turnamen: "));
            printChild(P);
            break;
        }
        case 9:
            printAll(L);
            break;
        case 0:
            cout << "Terima kasih." << endl;
            break;
        default:
            cout << "Menu tidak tersedia." << endl;
        }
    }

    // bersihkan seluruh memori sebelum keluar
    while (L.first != nullptr)
        deleteParent(L, L.first->info.nama);
    return 0;
}
