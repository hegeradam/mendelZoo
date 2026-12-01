#pragma once

#include <string>

// The credit vault of the station. The books can be opened for the Imperial auditors, but never closed again.
class Treasury {
	std::string m_holderName;
	float m_balance;
	float m_withdrawalLimit;
	bool m_booksOpen;
	std::string m_log;

public:
	Treasury(std::string holderName, float withdrawalLimit);

	void depositCredits(float amount);
	void withdrawCredits(float amount);
	bool canWithdraw(float amount) const;
	float getBalance() const;
	void changeHolder(std::string newHolderName);
	std::string getHolderName() const;
	void changeWithdrawalLimit(float limit);
	void openBooks();
	void printLog() const;
	void printInfo() const;

private:
	void logEvent(std::string description);
	void logError(std::string description);
};
