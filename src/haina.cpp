#include "haina.h"
#include <iostream>

Haina::Haina() : Produs(), m_marime("XS"), m_material("necunoscut") {}

Haina::Haina(const std::string& nume, double pret, int cant, const std::string& marime, const std::string& material)
	: Produs(nume, pret, cant), m_marime(marime), m_material(material) {}

std::string Haina::GetCategorie() const {
	return "Haine";
}

double Haina::CalculValoareTotala() const {
	double valoare = Produs::CalculValoareTotala();
	if (m_material == "bumbac") {
		valoare *= 1.1;
	}
	return valoare;
}

void Haina::AfisareDetaliata() const {
	std::cout << "Nume: " << m_nume << ", pret: " << m_pret << ", cantitate: " << m_cantitate
		<< ", marime: " << m_marime << ", material: " << m_material << "\n";
}

void Haina::AfisareScurta() const {
	std::cout << "Haina: " << m_nume << "\n";
}
