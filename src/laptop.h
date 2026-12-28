#pragma once
#include <string>
#include "electronice.h"

class Laptop : public Electronice {
private:
	std::string m_procesor;
	int m_memorie;

public:
	Laptop();
	Laptop(const std::string& nume, double pret, int cant, const std::string& marca, int garantie, const std::string& procesor, int memorie);

	double CalculValoareTotala() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
