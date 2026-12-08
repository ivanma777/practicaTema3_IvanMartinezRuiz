#include <iostream>
#include <vector>
#include <Windows.h>
#include <memory>
#include <sstream>
#include <string>
#include <utility>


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

class MoverCommand : public Command
{
private:
    Mundo& mundo;
    int id;
    float nuevaX;
    float nuevaY;

    float posicionAnteriorX;
    float posicionAnteriorY;

public:
    MoverCommand(Mundo& mundo, int id, float x, float y)
        : mundo(mundo), id(id),
        nuevaX(x), nuevaY(y),
        posicionAnteriorX(0), posicionAnteriorY(0)
    {
    }

    void execute() override
    {
        if (ejecutado)
            return;

        Entidad* entidad = mundo.buscarEntidad(id);

        if (entidad == nullptr)
        {
           
            return;
        }

       
        posicionAnteriorX = entidad->getX();
        posicionAnteriorY = entidad->getY();

        if (mundo.moverEntidad(id, nuevaX, nuevaY))
        {
            ejecutado = true;
            std::cout << "se mueve" << std::endl;
        }
    }

    void undo() override
    {
        if (!ejecutado)
            return;

        if (mundo.moverEntidad(id, posicionAnteriorX, posicionAnteriorY))
        {
            ejecutado = false;
            std::cout << "Movimiento deshecho" << std::endl;
        }
    }
};

class EliminarCommand : public Command
{
private:
    Mundo& mundo;
    int id;

    float posicionAnteriorX;
    float posicionAnteriorY;

public:
    EliminarCommand(Mundo& mundo, int id): mundo(mundo), id(id), posicionAnteriorX(0), posicionAnteriorY(0)
    {
    }

    void execute() override
    {
        if (ejecutado)
            return;

        Entidad* entidad = mundo.buscarEntidad(id);

        if (entidad == nullptr)
        {
            std::cout << "Entidad no encontrada" << std::endl;
            return;
        }

       
        posicionAnteriorX = entidad->getX();
        posicionAnteriorY = entidad->getY();

        if (mundo.eliminarEntidad(id))
        {
            ejecutado = true;
            std::cout << "Entidad eliminada correctamente" << std::endl;
        }
    }

    void undo() override
    {
        if (!ejecutado)
            return;

        if (mundo.crearEntidad(id, posicionAnteriorX, posicionAnteriorY))
        {
            ejecutado = false;
            std::cout << "Eliminacion deshecha" << std::endl;
        }
    }
};

class ConseguirCommand : public Command
{
private:
    Jugador& jugador;
    int id;

public:
    ConseguirCommand(Jugador& jugador, int id): jugador(jugador), id(id)
    {
    }

    void execute() override
    {
        if (ejecutado)
            return;

        if (jugador.conseguirObjeto(id))
        {
            ejecutado = true;
            std::cout << "Objeto conseguido" << std::endl;
        }
        else
        {
            std::cout << "Objeto ya obtenido" << std::endl;
        }
    }

    void undo() override
    {
        if (!ejecutado)
            return;

        if (jugador.eliminarObjeto(id))
        {
            ejecutado = false;
            std::cout << "Objeto retirado " << std::endl;
        }
    }
};


#pragma endregion

#pragma region Consola

class Consola
{
private:
    Mundo& mundo;
    Jugador& jugador;

    bool sinParametrosExtra(std::istringstream& entrada)
    {
        std::string extra;

        if (entrada >> extra)
        {
            std::cout << "Error: demasiados parametros" << std::endl;
            return false;
        }

        return true;
    }

    std::vector<std::unique_ptr<Command>> historial;

public:

    Consola(Mundo& mundo, Jugador& jugador): mundo(mundo), jugador(jugador){}

    std::unique_ptr<Command> parse(const std::string& linea)
    {
        std::istringstream entrada(linea);
        std::string tipo;


        if (!(entrada >> tipo))
        {
            std::cout << "Error: comando vacio" << std::endl;
            return nullptr;
        }


        if (tipo == "CREAR")
        {
            int id;
            float x, y;

            if (!(entrada >> id >> x >> y))
            {
                std::cout << "Uso: CREAR ID X Y" << std::endl;
                return nullptr;
            }

            if (!sinParametrosExtra(entrada))
                return nullptr;

            return std::unique_ptr<Command>(new CrearCommand(mundo, id, x, y)
            );
        }


        else if (tipo == "MOVER")
        {
            int id;
            float x, y;

            if (!(entrada >> id >> x >> y))
            {
                std::cout << "Uso: MOVER ID X Y" << std::endl;
                return nullptr;
            }

            if (!sinParametrosExtra(entrada))
                return nullptr;

            return std::unique_ptr<Command>(new MoverCommand(mundo, id, x, y)
            );
        }


        else if (tipo == "ELIMINAR")
        {
            int id;

            if (!(entrada >> id))
            {
                std::cout << "Uso: ELIMINAR ID" << std::endl;
                return nullptr;
            }

            if (!sinParametrosExtra(entrada))
                return nullptr;

            return std::unique_ptr<Command>(new EliminarCommand(mundo, id)
            );
        }


        else if (tipo == "CONSEGUIR")
        {
            int id;

            if (!(entrada >> id))
            {
                std::cout << "Uso: CONSEGUIR ID" << std::endl;
                return nullptr;
            }

            if (!sinParametrosExtra(entrada))
                return nullptr;

            return std::unique_ptr<Command>(new ConseguirCommand(jugador, id));
        }


        else
        {
            std::cout << "Error: comando desconocido" << std::endl;
            return nullptr;
        }
    };
       
        void ejecutarLinea(const std::string & linea)
        {
            if (linea == "UNDO")
            {
                deshacerUltimo();
                return;
            }
            std::unique_ptr<Command> comando = parse(linea);

            if (comando == nullptr)
            {
                return;
            }

           
            comando->execute();

            
            if (comando->fueEjecutado())
            {
                historial.push_back(std::move(comando));
            }
        }

       
        size_t getNumeroComandos() const
        {
            return historial.size();
        }
       
        void deshacerUltimo()
        {
           
            if (historial.empty())
            {
                std::cout << "No hay comandos para deshacer" << std::endl;
                return;
            }

            
            historial.back()->undo();

           
            if (!historial.back()->fueEjecutado())
            {
                historial.pop_back();
            }
            else
            {
                std::cout << "No se pudo deshacer el comando" << std::endl;
            }
        }
};

#pragma endregion

int main()
{
    Mundo mundo;
    Jugador jugador;

    Consola consola(mundo, jugador);

    bool salirPrograma = false;

    std::cout << "==================================" << std::endl;
    std::cout << "       CONSOLA DEL VIDEOJUEGO     " << std::endl;
    std::cout << "==================================" << std::endl;

    while (!salirPrograma)
    {
        std::cout << "\nPulsa P para activar la consola..." << std::endl;

       
        while ((GetAsyncKeyState('P') & 0x8000) == 0)
        {
            Sleep(50);
        }

       
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        std::cout << "\nConsola activada." << std::endl;
        std::cout << "Escribe SALIR para cerrar la consola." << std::endl;
        std::cout << "Escribe FIN para terminar el programa." << std::endl;

       
        while (true)
        {
            std::string linea;

            std::cout << "\n> ";

            if (!std::getline(std::cin, linea))
            {
                salirPrograma = true;
                break;
            }

           
            if (linea == "SALIR")
            {
                std::cout << "Consola desactivada." << std::endl;
                break;
            }

          
            if (linea == "FIN")
            {
                salirPrograma = true;
                break;
            }

           
            consola.ejecutarLinea(linea);
        }
    }

    std::cout << "\nPrograma finalizado." << std::endl;

    return 0;
}