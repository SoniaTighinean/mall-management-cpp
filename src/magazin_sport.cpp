#include "magazin_sport.h"
#include <iostream>

MagazinSport::MagazinSport() : MagazinImbracaminte(), m_tip_sport("necunoscut") {}

MagazinSport::MagazinSport(const std::string& nume, const std::string& gen, bool cabina, const std::vector<std::string>& brand, const std::string& tip)
	: MagazinImbracaminte(nume, gen, cabina), m_branduri(brand), m_tip_sport(tip) {}

void MagazinSport::AfisareDetaliata() const {
	std::cout << "ID: " << m_id << ", Nume: " << m_nume
		<< ", Gen: " << m_gen << ", cabina de proba: " << (m_are_cabina ? "DA" : "NU")
		<< ", Branduri: ";
	for (std::size_t i = 0; i < m_branduri.size(); ++i) {
		if (i > 0) {
			std::cout << ", ";
		}
		std::cout << m_branduri[i];
	}
	std::cout << ", Tip Sport: " << m_tip_sport << "\n";
}

void MagazinSport::AfisareScurta() const {
	std::cout << "Magazin Sport: " << m_nume << "\n";
}

std::string MagazinSport::GetTipMagazin() const {
	return "Sport";
}
