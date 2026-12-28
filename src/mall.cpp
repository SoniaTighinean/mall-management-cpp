#include "mall.h"
#include <iostream>
#include <map>

Mall::Mall() : m_nume("necunoscut") {}

Mall::Mall(const std::string& nume) : m_nume(nume) {}

void Mall::AdaugaMagazin(std::shared_ptr<Magazin> magazin) {
	if (magazin != nullptr) {
		m_magazine.push_back(magazin);
	}
}

int Mall::GetNrMagazine() const {
	return static_cast<int>(m_magazine.size());
}

double Mall::CalculValoareTotala() const {
	double total = 0.0;
	for (const auto& m : m_magazine) {
		total += m->CalculValoareTotala();
	}
	return total;
}

int Mall::GetNrProduse() const {
	int total = 0;
	for (const auto& m : m_magazine) {
		total += m->GetNrProduse();
	}
	return total;
}

void Mall::AfisareDetaliata() const {
	std::cout << "Mall " << m_nume << ":\n";
	std::cout << "Magazine disponibile:\n";
	if (m_magazine.empty()) {
		std::cout << "Mall nu are magazine.\n";
	}

	for (const auto& m : m_magazine) {
		std::cout << "Magazin: " << m->GetNume() << ", Tip: " << m->GetTipMagazin() << "\n";
		m->AfiseazaInventar();
	}

	std::cout << "Numar magazine: " << GetNrMagazine() << "\n";
	std::cout << "Valoare totala produse: " << CalculValoareTotala() << " lei\n";
}

void Mall::AfiseazaStatisticiPeTip() const {
	std::map<std::string, double> statistici;

	for (const auto& m : m_magazine) {
		std::string tip = m->GetTipMagazin();
		double valoare = m->CalculValoareTotala();
		statistici[tip] += valoare;
	}

	std::cout << "Statistici pe tip:\n";
	for (const auto& [tip, valoare] : statistici) {
		std::cout << "  " << tip << ": " << valoare << " lei\n";
	}
}

void Mall::AfisareScurta() const {
	std::cout << "Nume Mall: " << m_nume << "\n";
}
