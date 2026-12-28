#pragma once
#include <string>
#include "haina.h"

class Pantaloni : public Haina {
private:
	std::string m_tip;
	int m_nr_buzunare;

public:
	Pantaloni();
	Pantaloni(const std::string& nume, double pret, int cant, const std::string& marime, const std::string& material, const std::string& tip, int nr);

	std::string GetTip() const {
		return m_tip;
	}

	int GetNrBuzunare() const {
		return m_nr_buzunare;
	}

	double CalculValoareTotala() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
