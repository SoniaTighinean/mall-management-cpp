#pragma once
#include <string>
#include "electronice.h"

class Telefon : public Electronice {
private:
	int m_stocare;
	int m_rezolutie;

public:
	Telefon();
	Telefon(const std::string& nume, double pret, int cant, const std::string& marca, int garantie, int stocare, int rezolutie);

	int GetStocare() const {
		return m_stocare;
	}

	int GetRezolutie() const {
		return m_rezolutie;
	}

	double CalculValoareTotala() const override;
	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
