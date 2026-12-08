#include <iostream>
#include <vector>


// CLASES PRINCIPALES

#pragma region Entidad

class Entidad
{
private:
    int id;
    float x;
    float y;

public:
    Entidad(int id, float x, float y) : id(id), x(x), y(y)
    {
    }

    int getId() const
    {
        return id;
    }

    float getX() const
    {
        return x;
    }

    float getY() const
    {
        return y;
    }

    void setPosicion(float x, float y)
    {
        this->x = x;
        this->y = y;
    }
};


#pragma endregion


#pragma region Objeto

class Objeto
{
private:
    int id;

public:
    Objeto(int id) : id(id)
    {
    }

    int getId() const
    {
        return id;
    }
};

#pragma endregion


#pragma region Mundo

class Mundo
{
private:
    std::vector<Entidad> entidades;

public:
    const std::vector<Entidad>& getEntidades() const
    {
        return entidades;
    }
};

#pragma endregion


#pragma region Jugador

class Jugador
{
private:
    std::vector<Objeto> inventario;

public:
    const std::vector<Objeto>& getInventario() const
    {
        return inventario;
    }
};

#pragma endregion


int main()
{

}