#include "Treasury.h"

#include "IncidentLog.h"

#include <iostream>

Treasury::Treasury(std::string holderName, float withdrawalLimit) {
	// Everything gets a safe value first, so the object is usable even if the checks refuse the inputs.
	m_holderName = "Unknown";
	m_balance = 0;
	m_withdrawalLimit = 0;
	m_booksOpen = false;
	m_log = "";

	changeHolder(holderName);
	changeWithdrawalLimit(withdrawalLimit);
}

void Treasury::depositCredits(float amount) {
	if (amount > 0) {
		m_balance += amount;
		logEvent("Deposited " + std::to_string(amount) + " credits");
	} else {
		logError("Cannot deposit " + std::to_string(amount) + " credits");
	}
}

void Treasury::withdrawCredits(float amount) {
	if (canWithdraw(amount)) {
		m_balance -= amount;
		logEvent("Withdrawn " + std::to_string(amount) + " credits");
	} else {
		logError("Cannot withdraw " + std::to_string(amount) + " credits");
	}
}

// The caller can ask first, so it does not have to guess whether withdrawCredits() succeeded.
bool Treasury::canWithdraw(float amount) const {
	return ((amount > 0) and (amount <= m_balance) and (amount <= m_withdrawalLimit));
}

float Treasury::getBalance() const {
	return m_balance;
}

void Treasury::changeHolder(std::string newHolderName) {
	if (newHolderName != "") {
		m_holderName = newHolderName;
		logEvent("New holder: " + newHolderName);
	} else {
		logError("The holder name cannot be empty");
	}
}

std::string Treasury::getHolderName() const {
	return m_holderName;
}

void Treasury::changeWithdrawalLimit(float limit) {
	if (limit > 0) {
		m_withdrawalLimit = limit;
		logEvent("Limit changed to " + std::to_string(limit) + " credits");
	} else {
		logError("Cannot set the limit to " + std::to_string(limit) + " credits");
	}
}

// The books can be opened only, the opposite direction is not possible.
void Treasury::openBooks() {
	m_booksOpen = true;
	logEvent("The books are open now");
}

void Treasury::printLog() const {
	std::cout << "\n--- Log ---\n";
	std::cout << m_log << std::endl;
}

void Treasury::printInfo() const {
	std::cout << "\n--- Treasury info ---\n";
	std::cout << "Holder: " << m_holderName << "\n";

	if (m_booksOpen) {
		std::cout << "Balance: " << m_balance << "\n";
		std::cout << "Limit: " << m_withdrawalLimit << "\n";
	}
	std::cout << "--- end of info ---" << std::endl;
}

void Treasury::logEvent(std::string description) {
	m_log += "Event: " + description + "\n";
}

void Treasury::logError(std::string description) {
	m_log += "Error: " + description + "\n";
	IncidentLog::instance()->report("Treasury", description, Incident::s_warning);
}
