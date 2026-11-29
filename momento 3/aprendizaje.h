#ifndef APRENDIZAJE_H
#define APRENDIZAJE_H

#include "geometria.h"

#include <array>
#include <cstddef>
#include <optional>

class aprendizaje
{
public:
    void registrar(punto posicion);
    std::optional<std::size_t> zona_prioritaria() const;
    const std::array<int, 3>& encuentros() const;

private:
    std::array<int, 3> m_encuentros{};
};

#endif
