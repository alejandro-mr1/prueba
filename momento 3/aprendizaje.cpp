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
    std::size_t zona_mayor = 0;
    for (std::size_t zona = 1; zona < m_encuentros.size(); ++zona)
    {
        // en caso de empate se conserva la primera zona.
        if (m_encuentros[zona] > m_encuentros[zona_mayor])
        {
            zona_mayor = zona;
        }
    }
    if (m_encuentros[zona_mayor] == 0)
    {
        return std::nullopt;
    }
    return zona_mayor;
}
