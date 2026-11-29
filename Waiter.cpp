#include <iostream>
#include "Waiter.h"

int Waiter::copyCount = 0;
int Waiter::moveCount = 0;

Waiter::Waiter() : id{ 1 }, experience{ 0 }, tablesServed{ 0 }, rating{ 0.0 }, note{ new int(0) } {
    std::cout << "Waiter: default constructor - " << "Id: " << id << ", " << "Experience: " << experience << ", " << "TablesServed: " << tablesServed << ", " << "Rating: " << rating << ", " << "Note: " << *note << std::endl;
}

Waiter::Waiter(int ownerid, int ownerexperience, int ownertablesServed, double ownerrating) :
    id(ownerid > 0 ? ownerid : 1),
    experience((ownerexperience >= 0 && ownerexperience <= 50) ? ownerexperience : 0),
    tablesServed((ownertablesServed >= 0 && ownertablesServed <= 20) ? ownertablesServed : 0),
    rating((ownerrating >= 0.0 && ownerrating <= 5.0) ? ownerrating : 0.0),
    note{ new int(0) }
{
    std::cout << "Waiter: default constructor - " << "Id: " << id << ", " << "Experience: " << experience << ", " << "TablesServed: " << tablesServed << ", " << "Rating: " << rating << ", " << "Note: " << *note << std::endl;
}

Waiter::Waiter(int ownerid) : id(ownerid > 0 ? ownerid : 1), experience{ 0 }, tablesServed{ 0 }, rating{ 0.0 }, note{ new int(0) } {
    std::cout << "Waiter: default constructor - " << "Id: " << id << ", " << "Experience: " << experience << ", " << "TablesServed: " << tablesServed << ", " << "Rating: " << rating << ", " << "Note: " << *note << std::endl;
}

Waiter::Waiter(const Waiter& other) : id(other.id), experience(other.experience), tablesServed(other.tablesServed), rating(other.rating)
{
    note = new int;
    *note = *other.note;
    std::cout << "Waiter: Copy constructor - " << "Id: " << id << ", " << "Experience: " << experience << ", " << "TablesServed: " << tablesServed << ", " << "Rating: " << rating << ", " << "Note: " << *note << std::endl;
    copyCount++;
}
Waiter::Waiter(Waiter&& other)noexcept : id(other.id), experience(other.experience), tablesServed(other.tablesServed), rating(other.rating), note(other.note)
{
    other.note = nullptr;
    std::cout << "Waiter: Move constructor - " << "Id: " << id << ", " << "Experience: " << experience << ", " << "TablesServed: " << tablesServed << ", " << "Rating: " << rating << ", " << "Note: " << 0 << std::endl;
    moveCount++;
}
// Виклик delete для nullptr у moved-from об’єкті безпечний, оскільки за стандартом C++ звільнення нульового вказівника нічого не робить (no-op).
Waiter::~Waiter() {
    std::cout << "Waiter: " << id << std::endl;
    delete note;
}

int Waiter::getid() const { return id; }
int Waiter::getexperience() const { return experience; }
int Waiter::gettablesServed() const { return tablesServed; }
double Waiter::getrating() const { return rating; }
int Waiter::getnote() const
{
    if (note == nullptr)
        return 0;
    else
        return *note;
}

void Waiter::setexperience(int ownerexperience) {
    if (ownerexperience >= 0 && ownerexperience <= 50) {
        experience = ownerexperience;
    }
}

void Waiter::setNote(int value) {
    if (note == nullptr) {
        note = new int;
        *note = value;
    }
    else
        *note = value;
}

bool Waiter::hasSameId(const Waiter& other) const {
    return id == other.id;
}

int Waiter::getCopyCount() { return copyCount; }
int Waiter::getMoveCount() { return moveCount; }
void Waiter::resetCounters() {
    copyCount = 0;
    moveCount = 0;
}
bool Waiter::isMovedFrom() const
{
    if (note == nullptr)
        return true;
    else
        return false;
}

void Waiter::print() const {
    std::cout << "Id: " << id << ", " << "Experience: " << experience << ", " << "TablesServed: " << tablesServed << ", " << "Rating: " << rating << ", ";
    if (note == nullptr)
        std::cout << "Note: " << 0 << std::endl;
    else
        std::cout << "Note: " << *note << std::endl;
}