#pragma once
#include <string>
#include "magazin_imbracaminte.h"

class MagazinCasual : public MagazinImbracaminte {
private:
	std::string m_colectie;

public:
	MagazinCasual();
	MagazinCasual(const std::string& nume, const std::string& gen, bool cabina, const std::string& colectie);

	std::string GetTipMagazin() const override;
	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
