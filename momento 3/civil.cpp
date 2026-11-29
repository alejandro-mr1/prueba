#include "civil.h"

civil::civil(punto posicion) : personaje(posicion)
{
}

bool civil::siguiendo() const
{
    return m_siguiendo;
}

bool civil::a_salvo() const
{
    return m_a_salvo;
}

void civil::rescatar()
{
    m_siguiendo = true;
}

void civil::llegar_a_salvo()
{
    m_siguiendo = false;
    m_a_salvo = true;
}
