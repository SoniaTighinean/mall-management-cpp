#include "magazin_imbracaminte.h"
#include <iostream>

MagazinImbracaminte::MagazinImbracaminte() : Magazin(), m_gen("unisex"), m_are_cabina(false) {}

MagazinImbracaminte::MagazinImbracaminte(const std::string& nume, const std::string& gen, bool cabina)
	: Magazin(nume), m_gen(gen), m_are_cabina(cabina) {}

void MagazinImbracaminte::AfisareDetaliata() const {
	std::cout << "ID: " << m_id << ", Nume: " << m_nume
		<< ", Gen: " << m_gen << ", cabina de proba: " << (m_are_cabina ? "DA" : "NU") << "\n";
}

void MagazinImbracaminte::AfisareScurta() const {
	std::cout << "Magazin Imbracaminte: " << m_nume << "\n";
}

std::string MagazinImbracaminte::GetTipMagazin() const {
	return "imbracaminte";
}
