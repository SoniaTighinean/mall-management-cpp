#include "telefon.h"
#include <iostream>

Telefon::Telefon() : Electronice(), m_stocare(0), m_rezolutie(0) {}

Telefon::Telefon(const std::string& nume, double pret, int cant, const std::string& marca, int garantie, int stocare, int rezolutie)
	: Electronice(nume, pret, cant, marca, garantie), m_stocare(stocare), m_rezolutie(rezolutie) {}

void Telefon::AfisareDetaliata() const {
	std::cout << "Nume: " << m_nume << ", pret: " << m_pret << ", cantitate: " << m_cantitate
		<< ", marca: " << m_marca << ", garantie: " << m_garantie << " luni"
		<< ", Spatiu stocare: " << m_stocare << "GB, Rezolutie Camera: " << m_rezolutie << "MP\n";
}

void Telefon::AfisareScurta() const {
	std::cout << "Telefon: " << m_nume << "\n";
}

double Telefon::CalculValoareTotala() const {
	double valoare = Electronice::CalculValoareTotala();
	if (m_stocare > 256) {
		valoare *= 1.25;
	}
	return valoare;
}
