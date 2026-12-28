#pragma once
#include <string>
#include <vector>
#include "magazin.h"

class MagazinElectronice : public Magazin {
private:
	bool m_are_service;
	std::vector<std::string> m_marci;

public:
	MagazinElectronice();
	MagazinElectronice(const std::string& nume, const std::vector<std::string>& marca, bool service);

	const std::vector<std::string>& GetMarci() const {
		return m_marci;
	}

	bool GetService() const {
		return m_are_service;
	}

	std::string GetTipMagazin() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
