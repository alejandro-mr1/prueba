#include "razonamiento.h"

conducta razonamiento::decidir(bool ve, bool oye, bool hay_objetivo, bool queda_busqueda) const
{
    if (ve)
    {
        return conducta::perseguir;
    }
    if (oye)
    {
        return conducta::investigar;
    }
    if (hay_objetivo || queda_busqueda)
    {
        return conducta::buscar;
    }
    return conducta::patrullar;
}
