#include "nivel.h"

nivel::nivel(punto inicio) : m_batman(inicio)
{
}

nivel::~nivel() = default;

const batman& nivel::batman_jugador() const
{
    return m_batman;
}

resultado nivel::resultado_actual() const
{
    return m_resultado;
}
