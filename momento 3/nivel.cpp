#include "nivel.h"

#include "batman.h"

nivel::nivel(punto inicio) : m_batman(std::make_unique<batman>(inicio))
{
}

nivel::~nivel() = default;

const batman& nivel::batman_jugador() const
{
    return *m_batman;
}

resultado nivel::resultado_actual() const
{
    return m_resultado;
}
