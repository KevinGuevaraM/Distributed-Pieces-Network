# Proyecto Integrador de redes y sistemas operativos

## Cuarta Etapa: Servidor Intermedio

En esta etapa nos enfocamos en crear un `servidor intermediario` que se integra con los `servidores piezas` existentes y se comunica con los `servidores intermediarios` en otras islas y maneja las solicitudes del cliente de manera eficiente. El objetivo principal de esto es asegurar la flexibilidad en la ejecución de los programas y establecer un método de enrutamiento confiable para las solicitudes de los `clientes`.

### Servidor Intermediario

El servidor `intermediario` tiene un papel central encargado de coordinar la comunicación entre `clientes y servidores de piezas`, además de enrutar las solicitudes hacia otros `intermediarios` que puedan cumplir la solicitud.

Mantiene dos `"mapas"` de rutas, uno que contiene las piezas asociadas directamente con este servidor y otro que tiene la información de otros servidores, esto para dar enrutamiento efectivo a las solicitudes del `cliente`. Esto ayudará a direccionar correctamente las solicitudes del `Cliente`, ya que no se puede comunicar directamente con los `servidores de piezas.`

### Manejo de conexiones

* `Conexión Intermediario-Cliente:` Se realiza mediante un socket `TCP` para facilitar las interacciones con el cliente.

* `Conexión Intermediario-Servidor Piezas:`  Asegura la seguridad y el control del acceso al servidor de piezas. Inicialmente se realiza en `UDP` para enviar su información, luego se mantiene un paso de mensajes mediante `TCP.`

* `Conexion Intermediario-Intermediario:` Se realiza mediante un socket `TCP` para solicitud de piezas, en las cuales solo direcciona la solicitud hacia un nuevo intermediario. En caso de ser una comunicación se realizará con `TCP` mediante otro puerto para mantener la información ordenada y el envío de información será mediante el `Struct UwU.`

##  Interacción de la tabla de rutas

### Tabla de rutas

La tabla de rutas se actualiza dinámicamente basado en las figuras disponibles de los servidores de piezas conectados. 

Si un `servidor de piezas` envía sus piezas y un `intermediario` lo escucha este guardará la información en su tabla de rutas propia para poder realizarle solicitudes. Cuando este se cierre enviará un mensaje el cuál dará la señal de actualizar la tabla. Estas rutinas se realizarán de la misma manera al recibir actualizaciones de otro `intermediario.`

## Esquema de manejo de solictud del Cliente

### Flujo de trabajo de la solicitud del cliente

![alt Flujo](./Flujo.png "diagrama")

1. Solicitud inicial del Cliente: Envía la solicitud al servidor intermediario en la red pública
2. Enrutamiento del Servidor Intermediario: Usa la tabla de rutas para identificar las piezas  del servidor de piezas que pueda atender la solicitud.
3. Solicitud enviada al servidor piezas: Dirige la solicitud del cliente al servidor identificado en la red privada.
4. Procesamiento de la solicitud: El servidor piezas recupera las piezas requeridas y envía una respuesta de vuelta al servidor intermediario
5. Servidor Intermediario responde al cliente: Regresa las piezas al cliente o devuelve error si no se logró completar la solicitud

## Apego al protocolo e integracion

### Protocolo
* El servidor intermediario sigue el protocolo definido como “StructUwU” para la comunicación con otros servidores
* Integra elementos del Protocolo HTTP para la comunicación efectiva de errores con los clientes.

### Integración
![alt Pruebas](./prueba1.png)

![alt Pruebas](./prueba2.png)

![alt Pruebas](./prueba3.png)


### Pruebas de servidores

**Casos:**
- Sin elementos
- Conexión al servidor piezas
- Solicitud del Cliente
- Solicitud incompleta, sin cumplir


### Limitaciones

-   El servidor intermediario unicamente puede recibir datos de los servidores de piezas si estos se levantan después, en caso de hacerlo antes no escuchará el mensaje que envían.

### Bitácora
    

### Créditos 

Created by: 
* Josué Briceño 
* Steven Castro
* Christopher Durán
* Kevin Guevara

☻
