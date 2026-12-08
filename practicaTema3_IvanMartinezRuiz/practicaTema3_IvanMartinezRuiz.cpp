#include <iostream>
#include <vector>
#include <Windows.h>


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

    
    bool crearEntidad(int id, float x, float y)
    {
       
        for (const Entidad& entidad : entidades)
        {
            if (entidad.getId() == id)
            {
                return false;
            }
        }

        entidades.push_back(Entidad(id, x, y));
        return true;
    }

    
    Entidad* buscarEntidad(int id)
    {
        for (Entidad& entidad : entidades)
        {
            if (entidad.getId() == id)
            {
                return &entidad;
            }
        }

        return nullptr;
    }

    
    bool moverEntidad(int id, float x, float y)
    {
        Entidad* entidad = buscarEntidad(id);

        if (entidad == nullptr)
        {
            return false;
        }

        entidad->setPosicion(x, y);
        return true;
    }

    
    bool eliminarEntidad(int id)
    {
        for (auto it = entidades.begin(); it != entidades.end(); ++it)
        {
            if (it->getId() == id)
            {
                entidades.erase(it);
                return true;
            }
        }

        return false;
    }

    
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

    bool conseguirObjeto(int id)
    {
        
        for (const Objeto& objeto : inventario)
        {
            if (objeto.getId() == id)
            {
                return false;
            }
        }

        inventario.push_back(Objeto(id));
        return true;
    }

  
    bool eliminarObjeto(int id)
    {
        for (auto it = inventario.begin(); it != inventario.end(); ++it)
        {
            if (it->getId() == id)
            {
                inventario.erase(it);
                return true;
            }
        }

        return false;
    }

  
    const std::vector<Objeto>& getInventario() const
    {
        return inventario;
    }
};

#pragma endregion

#pragma region Command

class Command
{
protected:
    bool ejecutado = false;

public:
    virtual ~Command() {}

    virtual void execute() = 0;
    virtual void undo() = 0;

    bool fueEjecutado() const
    {
        return ejecutado;
    }
};

#pragma endregion

#pragma region ComandosConcretos

class CrearCommand : public Command
{
private:
    Mundo& mundo;
    int id;
    float x;
    float y;

public:
    CrearCommand(Mundo& mundo, int id, float x, float y) : mundo(mundo), id(id), x(x), y(y)
    {
    }

    void execute() override
    {
        if (ejecutado)
            return;

        if (mundo.crearEntidad(id, x, y))
        {
            ejecutado = true;
            std::cout << "Entidad creada " << std::endl;
        }
        else
        {
            std::cout << "Error al crear la entidad" << std::endl;
        }
    }

    void undo() override
    {
        if (!ejecutado)
            return;

        if (mundo.eliminarEntidad(id))
        {
            ejecutado = false;
            std::cout << "Creacion eliminada" << std::endl;
        }
    }
};

#pragma endregion

int main()
{

}