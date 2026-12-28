#pragma once
#include <memory>
#include <string>
#include <vector>
#include "afisare.h"
#include "magazin.h"

class Mall : public Afisare {
private:
	std::string m_nume;
	std::vector<std::shared_ptr<Magazin>> m_magazine;

public:
	Mall();
	Mall(const std::string& nume);

	std::string GetNume() const {
		return m_nume;
	}

	const std::vector<std::shared_ptr<Magazin>>& GetMagazine() const {
		return m_magazine;
	}

	void AdaugaMagazin(std::shared_ptr<Magazin> magazin);
	double CalculValoareTotala() const;
	int GetNrProduse() const;
	int GetNrMagazine() const;

	void AfiseazaStatisticiPeTip() const;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;

	~Mall() override = default;
};
