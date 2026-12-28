#pragma once
#include <string>
#include "afisare.h"

class Produs : public Afisare {
protected:
	std::string m_nume;
	double m_pret;
	int m_cantitate;

public:
	Produs();
	Produs(const std::string& nume, double pret, int cant);

	std::string GetNume() const {
		return m_nume;
	}

	double GetPret() const {
		return m_pret;
	}

	int GetCantitate() const {
		return m_cantitate;
	}

	virtual std::string GetCategorie() const = 0;
	virtual double CalculValoareTotala() const;

	bool EsteDisponibil() const;
	bool EsteMaiScumpCa(const Produs& produs) const;
	bool Vinde(int cantitate);

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;

	virtual ~Produs() = default;
};
