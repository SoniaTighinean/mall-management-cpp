#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "afisare.h"
#include "electronice.h"
#include "haina.h"
#include "laptop.h"
#include "magazin.h"
#include "magazin_casual.h"
#include "magazin_electronice.h"
#include "magazin_imbracaminte.h"
#include "magazin_sport.h"
#include "mall.h"
#include "pantaloni.h"
#include "produs.h"
#include "telefon.h"
#include "tricou.h"

namespace {

std::string Trim(const std::string& s) {
	const auto first = s.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) {
		return "";
	}
	const auto last = s.find_last_not_of(" \t\r\n");
	return s.substr(first, last - first + 1);
}

std::string ToLower(std::string s) {
	std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
		return static_cast<char>(std::tolower(c));
	});
	return s;
}

bool ReadLine(const std::string& prompt, std::string& out) {
	std::cout << prompt;
	if (!std::getline(std::cin, out)) {
		return false;
	}
	out = Trim(out);
	return true;
}

bool ReadNonEmptyString(const std::string& prompt, std::string& out) {
	while (true) {
		if (!ReadLine(prompt, out)) {
			return false;
		}
		if (!out.empty()) {
			return true;
		}
		std::cout << "Valoare invalida. Textul nu poate fi gol.\n";
	}
}

bool ReadInt(const std::string& prompt, int minVal, int maxVal, int& out) {
	while (true) {
		std::string line;
		if (!ReadLine(prompt, line)) {
			return false;
		}
		try {
			std::size_t pos = 0;
			int value = std::stoi(line, &pos);
			if (pos == line.size() && value >= minVal && value <= maxVal) {
				out = value;
				return true;
			}
		} catch (const std::exception&) {
		}
		std::cout << "Valoare invalida. Introdu un numar intreg intre "
			<< minVal << " si " << maxVal << ".\n";
	}
}

bool ReadDoublePositive(const std::string& prompt, double& out) {
	while (true) {
		std::string line;
		if (!ReadLine(prompt, line)) {
			return false;
		}
		try {
			std::size_t pos = 0;
			double value = std::stod(line, &pos);
			if (pos == line.size() && std::isfinite(value) && value > 0.0) {
				out = value;
				return true;
			}
		} catch (const std::exception&) {
		}
		std::cout << "Valoare invalida. Introdu un numar real strict pozitiv (ex: 99.99).\n";
	}
}

bool ReadBool(const std::string& prompt, bool& out) {
	while (true) {
		std::string line;
		if (!ReadLine(prompt, line)) {
			return false;
		}
		std::string lower = ToLower(line);
		if (lower == "da" || lower == "d" || lower == "1" || lower == "true") {
			out = true;
			return true;
		}
		if (lower == "nu" || lower == "n" || lower == "0" || lower == "false") {
			out = false;
			return true;
		}
		std::cout << "Valoare invalida. Raspunde cu 'da' sau 'nu'.\n";
	}
}

std::shared_ptr<Magazin> SelecteazaMagazin(const Mall& mall) {
	const auto& magazine = mall.GetMagazine();
	if (magazine.empty()) {
		std::cout << "Nu exista magazine in mall.\n";
		return nullptr;
	}

	std::cout << "\nSelecteaza magazinul:\n";
	for (std::size_t i = 0; i < magazine.size(); ++i) {
		std::cout << "  " << (i + 1) << ". " << magazine[i]->GetNume()
			<< " (" << magazine[i]->GetTipMagazin() << ", ID: " << magazine[i]->GetId() << ")\n";
	}

	int optiune = 0;
	if (!ReadInt("Numar magazin (0 pentru anulare): ", 0, static_cast<int>(magazine.size()), optiune)) {
		return nullptr;
	}
	if (optiune == 0) {
		return nullptr;
	}
	return magazine[static_cast<std::size_t>(optiune - 1)];
}

void ListareMagazineSiInventar(const Mall& mall) {
	const auto& magazine = mall.GetMagazine();
	std::cout << "\n=== " << mall.GetNume() << " - Magazine si Inventar ===\n";
	if (magazine.empty()) {
		std::cout << "Mall-ul nu are magazine.\n";
		return;
	}

	for (const auto& m : magazine) {
		std::cout << "\n";
		m->AfisareDetaliata();
		std::cout << "Tip: " << m->GetTipMagazin()
			<< ", Numar produse: " << m->GetNrProduse()
			<< ", Valoare totala: " << m->CalculValoareTotala() << " lei\n";
		m->AfiseazaInventar();
	}
}

void AdaugareProdus(Mall& mall) {
	auto magazin = SelecteazaMagazin(mall);
	if (!magazin) {
		return;
	}

	std::cout << "\nTip produs:\n"
		<< "  1. Electronice\n"
		<< "  2. Laptop\n"
		<< "  3. Telefon\n"
		<< "  4. Haina\n"
		<< "  5. Tricou\n"
		<< "  6. Pantaloni\n"
		<< "  0. Anulare\n";

	int tip = 0;
	if (!ReadInt("Alege tipul produsului: ", 0, 6, tip) || tip == 0) {
		return;
	}

	std::string nume;
	double pret = 0.0;
	int cantitate = 0;
	if (!ReadNonEmptyString("Nume produs: ", nume) ||
		!ReadDoublePositive("Pret (lei): ", pret) ||
		!ReadInt("Cantitate (stoc): ", 0, 1000000, cantitate)) {
		return;
	}

	std::shared_ptr<Produs> produs;
	if (tip == 1 || tip == 2 || tip == 3) {
		std::string marca;
		int garantie = 0;
		if (!ReadNonEmptyString("Marca: ", marca) ||
			!ReadInt("Garantie (luni): ", 0, 120, garantie)) {
			return;
		}
		if (tip == 1) {
			produs = std::make_shared<Electronice>(nume, pret, cantitate, marca, garantie);
		} else if (tip == 2) {
			std::string procesor;
			int memorie = 0;
			if (!ReadNonEmptyString("Procesor: ", procesor) ||
				!ReadInt("Memorie RAM (GB): ", 1, 1024, memorie)) {
				return;
			}
			produs = std::make_shared<Laptop>(nume, pret, cantitate, marca, garantie, procesor, memorie);
		} else {
			int stocare = 0;
			int rezolutie = 0;
			if (!ReadInt("Spatiu stocare (GB): ", 1, 4096, stocare) ||
				!ReadInt("Rezolutie camera (MP): ", 1, 500, rezolutie)) {
				return;
			}
			produs = std::make_shared<Telefon>(nume, pret, cantitate, marca, garantie, stocare, rezolutie);
		}
	} else {
		std::string marime;
		std::string material;
		if (!ReadNonEmptyString("Marime: ", marime) ||
			!ReadNonEmptyString("Material: ", material)) {
			return;
		}
		if (tip == 4) {
			produs = std::make_shared<Haina>(nume, pret, cantitate, marime, material);
		} else if (tip == 5) {
			std::string culoare;
			bool imprimeu = false;
			if (!ReadNonEmptyString("Culoare: ", culoare) ||
				!ReadBool("Are imprimeu? (da/nu): ", imprimeu)) {
				return;
			}
			produs = std::make_shared<Tricou>(nume, pret, cantitate, marime, material, culoare, imprimeu);
		} else {
			std::string tipPantaloni;
			int nrBuzunare = 0;
			if (!ReadNonEmptyString("Tip pantaloni: ", tipPantaloni) ||
				!ReadInt("Numar buzunare: ", 0, 20, nrBuzunare)) {
				return;
			}
			produs = std::make_shared<Pantaloni>(nume, pret, cantitate, marime, material, tipPantaloni, nrBuzunare);
		}
	}

	magazin->AdaugaProdus(produs);
	std::cout << "Produs adaugat in magazinul " << magazin->GetNume() << ":\n  ";
	produs->AfisareDetaliata();
}

void CautareProdus(const Mall& mall) {
	std::string termen;
	if (!ReadNonEmptyString("\nIntrodu numele (sau o parte din nume) produsului: ", termen)) {
		return;
	}

	bool gasit = false;
	std::cout << "\n=== Rezultate cautare pentru \"" << termen << "\" ===\n";
	for (const auto& magazin : mall.GetMagazine()) {
		auto rezultate = magazin->CautaProduseDupaNume(termen);
		for (const auto& produs : rezultate) {
			gasit = true;
			std::cout << "[" << magazin->GetNume() << "] ";
			produs->AfisareDetaliata();
		}
	}

	if (!gasit) {
		std::cout << "Nu a fost gasit niciun produs care sa corespunda cautarii.\n";
	}
}

void VanzareProdus(Mall& mall) {
	auto magazin = SelecteazaMagazin(mall);
	if (!magazin) {
		return;
	}

	const auto& inventar = magazin->GetInventar();
	if (inventar.empty()) {
		std::cout << "Magazinul " << magazin->GetNume() << " nu are produse in inventar.\n";
		return;
	}

	std::cout << "\nProduse in " << magazin->GetNume() << ":\n";
	for (std::size_t i = 0; i < inventar.size(); ++i) {
		std::cout << "  " << (i + 1) << ". ";
		inventar[i]->AfisareDetaliata();
	}

	int index = 0;
	if (!ReadInt("Alege produsul de vandut (0 pentru anulare): ", 0, static_cast<int>(inventar.size()), index) || index == 0) {
		return;
	}

	auto produs = inventar[static_cast<std::size_t>(index - 1)];
	if (!produs->EsteDisponibil()) {
		std::cout << "Produsul \"" << produs->GetNume() << "\" nu este disponibil (stoc 0).\n";
		return;
	}

	int cantitate = 0;
	if (!ReadInt("Cantitate de vandut (stoc disponibil: " + std::to_string(produs->GetCantitate()) + "): ",
			1, produs->GetCantitate(), cantitate)) {
		return;
	}

	if (produs->Vinde(cantitate)) {
		std::cout << "Vanzare efectuata: " << cantitate << " x " << produs->GetNume()
			<< " (" << (produs->GetPret() * cantitate) << " lei). Stoc ramas: "
			<< produs->GetCantitate() << ".\n";
	} else {
		std::cout << "Vanzarea nu a putut fi efectuata.\n";
	}
}

void AfisareStatistici(const Mall& mall) {
	std::cout << "\n=== Statistici " << mall.GetNume() << " ===\n";
	std::cout << "Numar magazine: " << mall.GetNrMagazine() << "\n";
	std::cout << "Numar total produse in stoc: " << mall.GetNrProduse() << "\n";
	std::cout << "Valoare totala mall: " << mall.CalculValoareTotala() << " lei\n\n";

	mall.AfiseazaStatisticiPeTip();

	std::cout << "\nDetalii pe magazin:\n";
	for (const auto& m : mall.GetMagazine()) {
		std::cout << "  - " << m->GetNume() << " (" << m->GetTipMagazin() << "): "
			<< m->GetNrProduse() << " produse, valoare " << m->CalculValoareTotala() << " lei"
			<< ", Electronice: " << m->NrProduseCategorie("Electronice")
			<< ", Haine: " << m->NrProduseCategorie("Haine");
		auto maxim = m->GetCelMaiScumpProdus();
		if (maxim) {
			std::cout << ", Cel mai scump: " << maxim->GetNume() << " (" << maxim->GetPret() << " lei)";
		}
		std::cout << "\n";
	}
}

std::shared_ptr<Mall> CreeazaDateDemo() {
	auto afi = std::make_shared<Mall>("Afi Cotroceni");

	auto m1 = std::make_shared<MagazinSport>("InterSport", "unisex", true, std::vector<std::string>{"nike", "adidas"}, "baschet");
	auto m2 = std::make_shared<MagazinCasual>("ZARA", "femei", true, "primavara 2025");
	auto m3 = std::make_shared<MagazinCasual>("Berska", "unisex", false, "toamna 2025");
	std::vector<std::string> marci = {"Apple", "Samsung", "Lenovo"};
	auto m4 = std::make_shared<MagazinElectronice>("Altex", marci, true);

	auto p1 = std::make_shared<Tricou>("Tricou adidas", 50.0, 2, "M", "bumbac", "rosu", true);
	auto p2 = std::make_shared<Laptop>("Laptop ASUS", 5499.99, 1, "ASUS", 24, "Intel i7", 16);
	auto p3 = std::make_shared<Telefon>("Iphone 16", 4599.99, 2, "Apple", 48, 256, 8);
	auto p4 = std::make_shared<Haina>("Bluza", 100.00, 1, "M", "bumbac");
	auto p5 = std::make_shared<Electronice>("Aspirator", 2499.99, 3, "DELL", 12);

	afi->AdaugaMagazin(m1);
	afi->AdaugaMagazin(m2);
	afi->AdaugaMagazin(m3);
	afi->AdaugaMagazin(m4);

	m1->AdaugaProdus(p1);
	m4->AdaugaProdus(p2);
	m4->AdaugaProdus(p3);
	m2->AdaugaProdus(p4);
	m4->AdaugaProdus(p5);

	return afi;
}

void AfiseazaMeniu() {
	std::cout << "\n=== Meniu Gestiune Mall ===\n"
		<< "1. Listare magazine si inventar\n"
		<< "2. Adaugare produs\n"
		<< "3. Cautare produs dupa nume\n"
		<< "4. Vanzare produs (scade stocul)\n"
		<< "5. Statistici mall\n"
		<< "0. Iesire\n";
}

} // namespace

int main() {
	std::cout << std::fixed << std::setprecision(2);
	auto mall = CreeazaDateDemo();

	std::cout << "Datele demo pentru mall-ul \"" << mall->GetNume() << "\" au fost incarcate.\n";

	while (true) {
		AfiseazaMeniu();
		int optiune = 0;
		if (!ReadInt("Alege o optiune: ", 0, 5, optiune)) {
			std::cout << "\nIesire din aplicatie.\n";
			break;
		}

		switch (optiune) {
			case 1:
				ListareMagazineSiInventar(*mall);
				break;
			case 2:
				AdaugareProdus(*mall);
				break;
			case 3:
				CautareProdus(*mall);
				break;
			case 4:
				VanzareProdus(*mall);
				break;
			case 5:
				AfisareStatistici(*mall);
				break;
			case 0:
				std::cout << "La revedere!\n";
				return 0;
			default:
				break;
		}
	}

	return 0;
}
