#pragma once

class Afisare {
public:
	virtual void AfisareDetaliata() const = 0;
	virtual void AfisareScurta() const = 0;
	virtual ~Afisare() = default;
};
