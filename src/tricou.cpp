#include "tricou.h"
#include <iostream>

Tricou::Tricou() : Haina(), m_culoare("alb"), m_are_imprimeu(false) {}

Tricou::Tricou(const std::string& nume, double pret, int cant, const std::string& marime, const std::string& material, const std::string& culoare, bool imprimeu)
	: Haina(nume, pret, cant, marime, material), m_culoare(culoare), m_are_imprimeu(imprimeu) {}

void Tricou::AfisareDetaliata() const {
	std::cout << "Nume: " << m_nume << ", pret: " << m_pret << ", cantitate: " << m_cantitate
		<< ", marime: " << m_marime << ", material: " << m_material
		<< ", Culoare: " << m_culoare << ", are imprimeu: " << (m_are_imprimeu ? "DA" : "NU") << "\n";
}

void Tricou::AfisareScurta() const {
	std::cout << "Tricou: " << m_nume << "\n";
}

double Tricou::CalculValoareTotala() const {
	double valoare = Haina::CalculValoareTotala();
	if (m_are_imprimeu) {
		valoare *= 1.1;
	}
	return valoare;
}
