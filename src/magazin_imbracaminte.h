#pragma once
#include <string>
#include "magazin.h"

class MagazinImbracaminte : public Magazin {
protected:
	std::string m_gen;
	bool m_are_cabina;

public:
	MagazinImbracaminte();
	MagazinImbracaminte(const std::string& nume, const std::string& gen, bool cabina);

	std::string GetTipMagazin() const override;
	void AfisareDetaliata() const override;
	void AfisareScurta() const override;
};
