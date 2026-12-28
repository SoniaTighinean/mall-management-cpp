#include "pantaloni.h"
#include <iostream>

Pantaloni::Pantaloni() : Haina(), m_tip("scurti"), m_nr_buzunare(0) {}

Pantaloni::Pantaloni(const std::string& nume, double pret, int cant, const std::string& marime, const std::string& material, const std::string& tip, int nr)
	: Haina(nume, pret, cant, marime, material), m_tip(tip), m_nr_buzunare(nr) {}

void Pantaloni::AfisareDetaliata() const {
	std::cout << "Nume: " << m_nume << ", pret: " << m_pret << ", cantitate: " << m_cantitate
		<< ", marime: " << m_marime << ", material: " << m_material
		<< ", Tip: " << m_tip << ", nr_buzunare: " << m_nr_buzunare << "\n";
}

void Pantaloni::AfisareScurta() const {
	std::cout << "Pantaloni: " << m_nume << "\n";
}

double Pantaloni::CalculValoareTotala() const {
	double valoare = Haina::CalculValoareTotala();
	if (m_nr_buzunare > 4) {
		valoare *= 1.15;
	}
	return valoare;
}
