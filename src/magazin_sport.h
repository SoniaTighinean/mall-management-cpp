#pragma once
#include <string>
#include <vector>
#include "magazin_imbracaminte.h"

class MagazinSport : public MagazinImbracaminte {
private:
	std::vector<std::string> m_branduri;
	std::string m_tip_sport;

public:
	MagazinSport();
	MagazinSport(const std::string& nume, const std::string& gen, bool cabina, const std::vector<std::string>& brand, const std::string& tip);

	std::string GetTipMagazin() const override;

	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
