#pragma once
#include <memory>
#include <string>
#include <vector>
#include "afisare.h"
#include "produs.h"

class Magazin : public Afisare {
protected:
	static int next_id;
	int m_id;
	std::string m_nume;
	std::vector<std::shared_ptr<Produs>> m_inventar;

public:
	Magazin();
	Magazin(const std::string& nume);

	int GetId() const {
		return m_id;
	}

	std::string GetNume() const {
		return m_nume;
	}

	const std::vector<std::shared_ptr<Produs>>& GetInventar() const {
		return m_inventar;
	}

	void AdaugaProdus(std::shared_ptr<Produs> produs);
	void AfiseazaInventar() const;
	double CalculValoareTotala() const;
	int GetNrProduse() const;

	virtual std::string GetTipMagazin() const = 0;

	int NrProduseCategorie(const std::string& categorie) const;
	std::shared_ptr<Produs> GetCelMaiScumpProdus() const;
	std::vector<std::shared_ptr<Produs>> CautaProduseDupaNume(const std::string& termen) const;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;

	virtual ~Magazin() = default;
};
