#include "turnamen.h"

void createList(ListTurnamen &L)
{
    L.first = nullptr;
}

adrParent createParent(string nama, string game, long long prizePool)
{
    adrParent P = new elmParent;
    P->info.nama = nama;
    P->info.game = game;
    P->info.prizePool = prizePool;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrChild createChild(string idMatch, string timA, string timB, string skor, string status)
{
    adrChild C = new elmChild;
    C->info.idMatch = idMatch;
    C->info.timA = timA;
    C->info.timB = timB;
    C->info.skor = skor;
    C->info.status = status;
    C->next = nullptr;
    return C;
}

// ---------- Parent ----------

void insertParent(ListTurnamen &L, adrParent P)
{
    if (P == nullptr)
        return;
    if (L.first == nullptr)
    {
        L.first = P;
    }
    else
    {
        adrParent Q = L.first;
        while (Q->next != nullptr)
            Q = Q->next;
        Q->next = P;
    }
}

adrParent findParent(ListTurnamen L, string nama)
{
    adrParent P = L.first;
    while (P != nullptr)
    {
        if (P->info.nama == nama)
            return P;
        P = P->next;
    }
    return nullptr;
}

static void deleteAllChild(adrParent P)
{
    while (P->firstChild != nullptr)
    {
        adrChild C = P->firstChild;
        P->firstChild = C->next;
        delete C;
    }
}

bool deleteParent(ListTurnamen &L, string nama)
{
    if (L.first == nullptr)
        return false; // list kosong

    adrParent target = nullptr;

    if (L.first->info.nama == nama)
    { // posisi awal
        target = L.first;
        L.first = target->next;
    }
    else
    { // tengah / akhir
        adrParent prev = L.first;
        while (prev->next != nullptr && prev->next->info.nama != nama)
        {
            prev = prev->next;
        }
        if (prev->next == nullptr)
            return false; // tidak ditemukan
        target = prev->next;
        prev->next = target->next;
    }

    deleteAllChild(target);
    delete target;
    return true;
}

void printParent(ListTurnamen L)
{
    if (L.first == nullptr)
    {
        cout << "Belum ada turnamen." << endl;
        return;
    }
    int no = 1;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        cout << no++ << ". " << P->info.nama
             << " | Game: " << P->info.game
             << " | Prize Pool: " << P->info.prizePool << endl;
    }
}

// ---------- Child ----------

void insertChild(adrParent P, adrChild C)
{
    if (P == nullptr || C == nullptr)
        return;
    if (P->firstChild == nullptr)
    {
        P->firstChild = C;
    }
    else
    {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr)
            Q = Q->next;
        Q->next = C;
    }
}

adrChild findChild(adrParent P, string idMatch)
{
    if (P == nullptr)
        return nullptr;
    adrChild C = P->firstChild;
    while (C != nullptr)
    {
        if (C->info.idMatch == idMatch)
            return C;
        C = C->next;
    }
    return nullptr;
}

adrChild findChildAll(ListTurnamen L, string idMatch, adrParent &owner)
{
    owner = nullptr;
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        adrChild C = findChild(P, idMatch);
        if (C != nullptr)
        {
            owner = P;
            return C;
        }
    }
    return nullptr;
}

bool deleteChild(adrParent P, string idMatch)
{
    if (P == nullptr || P->firstChild == nullptr)
        return false;

    adrChild target = nullptr;

    if (P->firstChild->info.idMatch == idMatch)
    { // child pertama
        target = P->firstChild;
        P->firstChild = target->next;
    }
    else
    {
        adrChild prev = P->firstChild;
        while (prev->next != nullptr && prev->next->info.idMatch != idMatch)
        {
            prev = prev->next;
        }
        if (prev->next == nullptr)
            return false;
        target = prev->next;
        prev->next = target->next;
    }

    delete target;
    return true;
}

void printChild(adrParent P)
{
    if (P == nullptr)
    {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    if (P->firstChild == nullptr)
    {
        cout << "   Belum ada pertandingan." << endl;
        return;
    }
    for (adrChild C = P->firstChild; C != nullptr; C = C->next)
    {
        cout << "   [" << C->info.idMatch << "] "
             << C->info.timA << " vs " << C->info.timB
             << " | Skor: " << C->info.skor
             << " | Status: " << C->info.status << endl;
    }
}

// ---------- Traversal ----------

void printAll(ListTurnamen L)
{
    if (L.first == nullptr)
    {
        cout << "Belum ada turnamen." << endl;
        return;
    }
    for (adrParent P = L.first; P != nullptr; P = P->next)
    {
        cout << "Turnamen: " << P->info.nama
             << " | Game: " << P->info.game
             << " | Prize Pool: " << P->info.prizePool << endl;
        printChild(P);
        cout << "------------------------------------------" << endl;
    }
}
