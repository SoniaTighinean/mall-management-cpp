#include "electronice.h"
#include <iostream>

Electronice::Electronice() : Produs(), m_marca("necunoscut"), m_garantie(0) {}

Electronice::Electronice(const std::string& nume, double pret, int cant, const std::string& marca, int garantie)
	: Produs(nume, pret, cant), m_marca(marca), m_garantie(garantie) {}

std::string Electronice::GetCategorie() const {
	return "Electronice";
}

void Electronice::AfisareDetaliata() const {
	std::cout << "Nume: " << m_nume << ", pret: " << m_pret << ", cantitate: " << m_cantitate
		<< ", marca: " << m_marca << ", garantie: " << m_garantie << " luni\n";
}

void Electronice::AfisareScurta() const {
	std::cout << "Electronice: " << m_nume << "\n";
}

double Electronice::CalculValoareTotala() const {
	double valoare = Produs::CalculValoareTotala();
	if (m_garantie > 24) {
		valoare *= 1.20;
	}
	return valoare;
}
