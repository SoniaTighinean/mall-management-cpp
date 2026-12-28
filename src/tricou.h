#pragma once
#include <string>
#include "haina.h"

class Tricou : public Haina {
private:
	std::string m_culoare;
	bool m_are_imprimeu;

public:
	Tricou();
	Tricou(const std::string& nume, double pret, int cant, const std::string& marime, const std::string& material, const std::string& culoare, bool imprimeu);

	std::string GetCuloare() const {
		return m_culoare;
	}

	bool GetImprimeu() const {
		return m_are_imprimeu;
	}

	double CalculValoareTotala() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
