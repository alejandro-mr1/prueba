#include "accion.h"

#include <algorithm>
#include <array>
#include <limits>
#include <queue>

namespace
{
constexpr int celda = 16;
constexpr int columnas = static_cast<int>(ancho_vista) / celda;
constexpr int filas = static_cast<int>(alto_vista) / celda;
constexpr int total_celdas = columnas * filas;
constexpr double radio_guardia = 9.0;

punto centro(int indice)
{
    return {static_cast<double>(indice % columnas * celda + celda / 2),
            static_cast<double>(indice / columnas * celda + celda / 2)};
}

int celda_cercana(punto p, const std::array<bool, total_celdas>& bloqueada)
{
    double menor = std::numeric_limits<double>::infinity();
    int resultado = -1;
    for (int i = 0; i < total_celdas; ++i)
    {
        if (bloqueada[i])
        {
            continue;
        }
        const punto delta = centro(i) - p;
        const double distancia_cuadrada = producto(delta, delta);
        if (distancia_cuadrada < menor)
        {
            menor = distancia_cuadrada;
            resultado = i;
        }
    }
    return resultado;
}

std::array<bool, total_celdas> identificar_celdas_bloqueadas(const std::vector<rectangulo>& paredes)
{
    // el radio del guardia deja un margen de paso junto a las paredes.
    std::array<bool, total_celdas> bloqueada{};
    for (int i = 0; i < total_celdas; ++i)
    {
        const punto centro_celda = centro(i);
        for (const rectangulo& pared : paredes)
        {
            if (pared.ampliado(radio_guardia).contiene(centro_celda))
            {
                bloqueada[i] = true;
                break;
            }
        }
    }
    return bloqueada;
}

std::array<int, 4> obtener_vecinos(int actual)
{
    const int x = actual % columnas;
    const int y = actual / columnas;
    std::array<int, 4> vecinos{{-1, -1, -1, -1}};
    if (x > 0)
    {
        vecinos[0] = actual - 1;
    }
    if (x + 1 < columnas)
    {
        vecinos[1] = actual + 1;
    }
    if (y > 0)
    {
        vecinos[2] = actual - columnas;
    }
    if (y + 1 < filas)
    {
        vecinos[3] = actual + columnas;
    }
    return vecinos;
}

std::vector<punto> reconstruir_ruta(int inicio, int final, const std::array<int, total_celdas>& previo)
{
    std::vector<punto> ruta;
    for (int actual = final; actual != inicio; actual = previo[actual])
    {
        ruta.push_back(centro(actual));
    }
    ruta.push_back(centro(inicio));
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}

std::vector<punto> buscar_ruta(punto origen, punto destino, const std::vector<rectangulo>& paredes)
{
    const std::array<bool, total_celdas> bloqueada = identificar_celdas_bloqueadas(paredes);
    const int inicio = celda_cercana(origen, bloqueada);
    const int final = celda_cercana(destino, bloqueada);
    if (inicio < 0 || final < 0)
    {
        return {};
    }

    std::array<int, total_celdas> previo;
    previo.fill(-1);
    std::queue<int> cola;
    previo[inicio] = inicio;
    cola.push(inicio);
    while (!cola.empty() && previo[final] == -1)
    {
        const int actual = cola.front();
        cola.pop();
        const std::array<int, 4> vecinos = obtener_vecinos(actual);
        for (const int vecino : vecinos)
        {
            if (vecino < 0 || bloqueada[vecino] || previo[vecino] != -1 ||
                !linea_libre(centro(actual), centro(vecino), paredes, radio_guardia))
            {
                continue;
            }
            previo[vecino] = actual;
            cola.push(vecino);
        }
    }
    if (previo[final] == -1)
    {
        return {};
    }

    return reconstruir_ruta(inicio, final, previo);
}
}

punto accion::avanzar(punto desde, punto hacia, double rapidez, double dt, const std::vector<rectangulo>& paredes)
{
    m_espera -= dt;
    if (linea_libre(desde, hacia, paredes, radio_guardia))
    {
        reiniciar();
        return acercar(desde, hacia, rapidez * dt);
    }
    if (m_espera <= 0.0 || distancia(m_destino, hacia) > 36.0)
    {
        m_ruta = buscar_ruta(desde, hacia, paredes);
        m_destino = hacia;
        m_siguiente = 0;
        m_espera = 0.45;
    }
    if (m_siguiente >= m_ruta.size())
    {
        return desde;
    }
    while (m_siguiente + 1 < m_ruta.size() && linea_libre(desde, m_ruta[m_siguiente + 1], paredes, radio_guardia))
    {
        ++m_siguiente;
    }
    return acercar(desde, m_ruta[m_siguiente], rapidez * dt);
}

void accion::reiniciar()
{
    m_ruta.clear();
    m_siguiente = 0;
    m_espera = 0.0;
}
