# Práctica del Tema 3 – Patrones en videojuegos

## Descripción del proyecto

Implementación de una consola de comandos en C++ que permite gestionar entidades de un mundo y objetos del inventario de un jugador.

El sistema permite introducir instrucciones mediante texto, ejecutarlas y revertir las acciones realizadas mediante un sistema Undo.

## Estructura del código

Toda la lógica del proyecto se encuentra implementada en un único archivo.

Para facilitar la organización y lectura del código se han utilizado directivas `#pragma region`, que permiten dividir el archivo en diferentes secciones:

- **Entidad:** almacena el identificador y las coordenadas de las entidades.
- **Objeto:** almacena el identificador de los objetos.
- **Mundo:** gestiona la creación, búsqueda, movimiento y eliminación de entidades.
- **Jugador:** gestiona los objetos del inventario.
- **Command:** clase abstracta que define las operaciones `execute()` y `undo()`.
- **Comandos concretos:** implementan las acciones Crear, Mover, Eliminar y Conseguir.
- **Consola:** interpreta las instrucciones introducidas, genera los comandos correspondientes y gestiona su historial.
- **Main:** inicializa el sistema y controla la activación de la consola.

## Patrón de diseño utilizado

El patrón de diseño empleado es **Command**.

Se ha elegido este patrón porque permite encapsular cada operación en un objeto independiente y dirigirla hacia la clase responsable de ejecutarla.

La consola interpreta el texto introducido mediante la función parse() y genera el comando correspondiente. Cada comando concreto recibe una referencia a su destinatario:

- CrearCommand, MoverCommand y EliminarCommand trabajan con la clase Mundo.
- ConseguirCommand trabaja con la clase Jugador.

Aunque toda la implementación se encuentra en un único archivo, se ha considerado que el patrón Command es suficiente para resolver las necesidades de comunicación del proyecto.

No se han incorporado patrones adicionales, ya que no se consideró necesario aumentar la complejidad de la implementación para los requisitos planteados.

## Sistema Undo

Se ha implementado un sistema para revertir las operaciones realizadas.

La clase Consola almacena los comandos ejecutados correctamente en un vector. Cada comando implementa su propio método undo, conservando la información necesaria para restaurar el estado anterior.

Las acciones se deshacen siguiendo el orden inverso de ejecución (LIFO).

## Comandos disponibles
CREAR + ID X Y = Crea una entidad. 
MOVER + ID X Y =Modifica su posición. 
ELIMINAR + ID = Elimina una entidad. 
CONSEGUIR + ID = Añade un objeto al inventario.
UNDO = Deshace la última acción. 

(despues del + el ID, x , y son parametros a introducir)

## Uso de la consola

La consola se activa pulsando la tecla P.

Una vez activada, se pueden introducir los comandos mediante texto y pulsar Enter para ejecutarlos.

- SALIR: cierra la consola y permite volver a activarla posteriormente.
- FIN: finaliza el programa.
