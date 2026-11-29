#ifndef RAZONAMIENTO_H
#define RAZONAMIENTO_H

enum class conducta
{
    patrullar,
    investigar,
    perseguir,
    buscar
};

class razonamiento
{
public:
    conducta decidir(bool ve, bool oye, bool hay_objetivo, bool queda_busqueda) const;
};

#endif
