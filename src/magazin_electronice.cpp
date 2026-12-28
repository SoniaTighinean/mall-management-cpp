#include "magazin_electronice.h"
#include <iostream>

MagazinElectronice::MagazinElectronice() : Magazin(), m_are_service(false) {}

MagazinElectronice::MagazinElectronice(const std::string& nume, const std::vector<std::string>& marca, bool service)
	: Magazin(nume), m_are_service(service), m_marci(marca) {}

void MagazinElectronice::AfisareDetaliata() const {
	std::cout << "ID: " << m_id << ", Nume: " << m_nume << ", Marci: ";
	for (std::size_t i = 0; i < m_marci.size(); ++i) {
		if (i > 0) {
			std::cout << ", ";
		}
		std::cout << m_marci[i];
	}
	std::cout << ", are service: " << (m_are_service ? "DA" : "NU") << "\n";
}

void MagazinElectronice::AfisareScurta() const {
	std::cout << "Magazin Electronice: " << m_nume << "\n";
}

std::string MagazinElectronice::GetTipMagazin() const {
	return "Electronic";
}
