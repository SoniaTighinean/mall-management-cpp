# Mall Management (C++17)

A C++17 console application for managing a shopping mall, its stores, and product inventory. The application loads demo data for **Afi Cotroceni** at startup and provides an interactive console menu (in Romanian).

## Features

- **List stores and inventory** — displays each store's details, type, product count, total inventory value, and full list of products.
- **Add product** — add a new `Electronice`, `Laptop`, `Telefon`, `Haina`, `Tricou`, or `Pantaloni` item to a selected store with input validation.
- **Search product by name** — case-insensitive substring search across all stores.
- **Sell product** — select a store and product, enter a validated quantity within available stock, decrement stock, and display the sale total and remaining stock.
- **Mall statistics** — displays total store count, total products in stock, total mall value, value grouped by store type, and per-store summaries (category counts for `Electronice` and `Haine`, and the most expensive product).
- **Startup demo data** — preloads `Afi Cotroceni` with 4 stores (`InterSport`, `ZARA`, `Berska`, `Altex`) and 5 sample products.

### Inventory Value Rules

- `Produs`: `price * quantity`
- `Electronice`: `+20%` if warranty is greater than `24` months
  - `Laptop`: starts from `Electronice::CalculValoareTotala()`, then `+20%` if RAM is greater than `8` GB
  - `Telefon`: starts from `Electronice::CalculValoareTotala()`, then `+25%` if storage is greater than `256` GB
- `Haina`: `+10%` if material is `"bumbac"`
  - `Tricou`: starts from `Haina::CalculValoareTotala()`, then `+10%` if printed (`m_are_imprimeu`)
  - `Pantaloni`: starts from `Haina::CalculValoareTotala()`, then `+15%` if pocket count is greater than `4`

## OOP Concepts Used

- **Abstract classes / interfaces**: `Afisare` defines pure virtual methods `AfisareDetaliata()` and `AfisareScurta()`. `Produs` defines pure virtual `GetCategorie()`, and `Magazin` defines pure virtual `GetTipMagazin()`.
- **Inheritance hierarchies**:
  - `Afisare` ← `Produs` ← `Electronice` ← `Laptop`, `Telefon`
  - `Afisare` ← `Produs` ← `Haina` ← `Tricou`, `Pantaloni`
  - `Afisare` ← `Magazin` ← `MagazinElectronice`
  - `Afisare` ← `Magazin` ← `MagazinImbracaminte` ← `MagazinCasual`, `MagazinSport`
  - `Afisare` ← `Mall`
- **Polymorphism & virtual dispatch**: overridden `CalculValoareTotala()`, `AfisareDetaliata()`, `AfisareScurta()`, `GetCategorie()`, and `GetTipMagazin()` invoked through base-class pointers (`std::shared_ptr<Produs>`, `std::shared_ptr<Magazin>`).
- **Encapsulation**: class fields are `protected` or `private`, accessed through getters and validated methods (`Vinde`, `AdaugaProdus`).
- **Composition & smart pointers**: `Mall` manages stores via `std::vector<std::shared_ptr<Magazin>>`, and `Magazin` manages products via `std::vector<std::shared_ptr<Produs>>`.
- **Static class member**: `Magazin::next_id` assigns unique sequential IDs to stores.
- **Exception handling**: `Magazin::AdaugaProdus` throws `std::invalid_argument` for null pointers; input parsing catches `std::exception` from `std::stoi`/`std::stod`.
- **Virtual destructors**: defaulted virtual destructors across polymorphic base classes.

## Project Structure

```text
CMakeLists.txt
README.md
src/
  afisare.h
  produs.h / produs.cpp
  electronice.h / electronice.cpp
  laptop.h / laptop.cpp
  telefon.h / telefon.cpp
  haina.h / haina.cpp
  tricou.h / tricou.cpp
  pantaloni.h / pantaloni.cpp
  magazin.h / magazin.cpp
  magazin_electronice.h / magazin_electronice.cpp
  magazin_imbracaminte.h / magazin_imbracaminte.cpp
  magazin_casual.h / magazin_casual.cpp
  magazin_sport.h / magazin_sport.cpp
  mall.h / mall.cpp
  main.cpp
```

## Build & Run

Requires CMake 3.16+ and a C++17 compiler (MSVC, GCC, or Clang).

```bash
cmake -S . -B build
cmake --build build
```

Run the executable:

- **Windows (Visual Studio generator)**:
  ```powershell
  .\build\Debug\mall_management.exe
  ```
- **Linux / macOS / single-config generators**:
  ```bash
  ./build/mall_management
  ```
