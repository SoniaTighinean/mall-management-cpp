#pragma once
#include <string>
#include "produs.h"

class Electronice : public Produs {
protected:
	std::string m_marca;
	int m_garantie;

public:
	Electronice();
	Electronice(const std::string& nume, double pret, int cant, const std::string& marca, int garantie);

	std::string GetMarca() const {
		return m_marca;
	}

	int GetGarantie() const {
		return m_garantie;
	}

	std::string GetCategorie() const override;
	double CalculValoareTotala() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
