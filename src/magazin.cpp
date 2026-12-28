#include "magazin.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>

namespace {
std::string ToLowerCopy(const std::string& text) {
	std::string result = text;
	std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) {
		return static_cast<char>(std::tolower(c));
	});
	return result;
}
}

int Magazin::next_id = 0;

Magazin::Magazin() : m_id(++next_id), m_nume("necunoscut") {}

Magazin::Magazin(const std::string& nume) : m_id(++next_id), m_nume(nume) {}

void Magazin::AdaugaProdus(std::shared_ptr<Produs> produs) {
	if (!produs) {
		throw std::invalid_argument("Produsul e null");
	}
	m_inventar.push_back(produs);
}

void Magazin::AfiseazaInventar() const {
	std::cout << "Inventar " << m_nume << ":\n";
	if (m_inventar.empty()) {
		std::cout << "  (inventar gol)\n";
		return;
	}
	for (const auto& p : m_inventar) {
		std::cout << "  - ";
		p->AfisareDetaliata();
	}
}

double Magazin::CalculValoareTotala() const {
	double total = 0.0;
	for (const auto& p : m_inventar) {
		total += p->CalculValoareTotala();
	}
	return total;
}

int Magazin::GetNrProduse() const {
	int total = 0;
	for (const auto& p : m_inventar) {
		total += p->GetCantitate();
	}
	return total;
}

int Magazin::NrProduseCategorie(const std::string& categorie) const {
	int nr = 0;
	for (const auto& p : m_inventar) {
		if (p->GetCategorie() == categorie) {
			nr += p->GetCantitate();
		}
	}
	return nr;
}

std::shared_ptr<Produs> Magazin::GetCelMaiScumpProdus() const {
	if (m_inventar.empty()) {
		return nullptr;
	}

	auto maxim = m_inventar[0];
	for (const auto& p : m_inventar) {
		if (p->EsteMaiScumpCa(*maxim)) {
			maxim = p;
		}
	}
	return maxim;
}

std::vector<std::shared_ptr<Produs>> Magazin::CautaProduseDupaNume(const std::string& termen) const {
	std::vector<std::shared_ptr<Produs>> rezultate;
	std::string query = ToLowerCopy(termen);
	for (const auto& p : m_inventar) {
		if (ToLowerCopy(p->GetNume()).find(query) != std::string::npos) {
			rezultate.push_back(p);
		}
	}
	return rezultate;
}

void Magazin::AfisareDetaliata() const {
	std::cout << "ID: " << m_id << ", Nume: " << m_nume << "\n";
}

void Magazin::AfisareScurta() const {
	std::cout << "Magazin: " << m_nume << "\n";
}
