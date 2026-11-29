#include "aprendizaje.h"

#include <algorithm>

const std::array<int, 3>& aprendizaje::encuentros() const
{
    return m_encuentros;
}

void aprendizaje::registrar(punto posicion)
{
    const int zona = std::clamp(static_cast<int>(posicion.x / (ancho_vista / 3)), 0, 2);
    ++m_encuentros[zona];
}

std::optional<std::size_t> aprendizaje::zona_prioritaria() const
{
    const std::array<int, 3>::const_iterator mayor = std::max_element(m_encuentros.begin(), m_encuentros.end());
    if (*mayor == 0)
    {
        return std::nullopt;
    }
    return static_cast<std::size_t>(mayor - m_encuentros.begin());
}
