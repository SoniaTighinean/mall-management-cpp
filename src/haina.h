#pragma once
#include <string>
#include "produs.h"

class Haina : public Produs {
protected:
	std::string m_marime;
	std::string m_material;

public:
	Haina();
	Haina(const std::string& nume, double pret, int cant, const std::string& marime, const std::string& material);

	std::string GetMarime() const {
		return m_marime;
	}

	std::string GetMaterial() const {
		return m_material;
	}

	std::string GetCategorie() const override;
	double CalculValoareTotala() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
