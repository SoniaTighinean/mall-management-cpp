#include "magazin_casual.h"
#include <iostream>

MagazinCasual::MagazinCasual() : MagazinImbracaminte(), m_colectie("necunoscuta") {}

MagazinCasual::MagazinCasual(const std::string& nume, const std::string& gen, bool cabina, const std::string& colectie)
	: MagazinImbracaminte(nume, gen, cabina), m_colectie(colectie) {}

void MagazinCasual::AfisareDetaliata() const {
	std::cout << "ID: " << m_id << ", Nume: " << m_nume
		<< ", Gen: " << m_gen << ", cabina de proba: " << (m_are_cabina ? "DA" : "NU")
		<< ", Colectie: " << m_colectie << "\n";
}

void MagazinCasual::AfisareScurta() const {
	std::cout << "MagazinCasual: " << m_nume << "\n";
}

std::string MagazinCasual::GetTipMagazin() const {
	return "Casual";
}
