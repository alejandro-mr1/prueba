#ifndef CIVIL_H
#define CIVIL_H

#include "geometria.h"
#include "personaje.h"

class civil final : public personaje
{
public:
    explicit civil(punto posicion);
    void rescatar();
    void llegar_a_salvo();
    bool siguiendo() const;
    bool a_salvo() const;

private:
    bool m_siguiendo = false;
    bool m_a_salvo = false;
};

#endif
