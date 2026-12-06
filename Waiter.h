#ifndef WAITER_H
#define WAITER_H

class Waiter {
private:
	int id;
	int experience;
	int tablesServed;
	double rating;
	int* note;
	static int copyCount;
	static int moveCount;
public:
	Waiter();
	Waiter(int ownerid, int ownerexperience, int ownertablesServed, double ownerrating);
	Waiter(int ownerid);
	// Клас напряму керує динамічною пам'яттю через сирий вказівник note, тому для уникнення витоків та double free потрібні всі п'ять методів.
	~Waiter();
	Waiter(const Waiter& other);
	Waiter& operator=(const Waiter& rhs);
	Waiter(Waiter&& other) noexcept;
	Waiter& operator=( Waiter&& rhs) noexcept;
	friend std::ostream& operator<<(std::ostream& os, const Waiter& obj);
	friend bool operator==(const Waiter& lhs, const Waiter& rhs);
	bool operator!() const;
	int getid() const;
	int getexperience() const;
	int gettablesServed() const;
	double getrating() const;

	void setexperience(int ownerexperience);
	void setNote(int value);
	bool hasSameId(const Waiter& other) const;

	int getnote() const;

	static int getCopyCount();
	static int getMoveCount();
	static void resetCounters();
	bool isMovedFrom() const;

	void print() const;
};

bool operator!=(const Waiter& lhs, const Waiter& rhs);
bool operator<(const Waiter& lhs, const Waiter& rhs);

#endif