#include "laptop.h"
#include <iostream>

Laptop::Laptop() : Electronice(), m_procesor("intel"), m_memorie(0) {}

Laptop::Laptop(const std::string& nume, double pret, int cant, const std::string& marca, int garantie, const std::string& procesor, int memorie)
	: Electronice(nume, pret, cant, marca, garantie), m_procesor(procesor), m_memorie(memorie) {}

void Laptop::AfisareDetaliata() const {
	std::cout << "Nume: " << m_nume << ", pret: " << m_pret << ", cantitate: " << m_cantitate
		<< ", marca: " << m_marca << ", garantie: " << m_garantie << " luni"
		<< ", Procesor: " << m_procesor << ", memorieRAM: " << m_memorie << "GB\n";
}

void Laptop::AfisareScurta() const {
	std::cout << "Laptop: " << m_nume << "\n";
}

double Laptop::CalculValoareTotala() const {
	double valoare = Electronice::CalculValoareTotala();
	if (m_memorie > 8) {
		valoare *= 1.2;
	}
	return valoare;
}
