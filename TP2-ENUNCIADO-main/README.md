<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

# TP2

## Repositorio de Nicolas Valencia - 112776 - nvalencia@fi.uba.ar

---
##  Funcionamiento

Se definen las posiciones maximas donde se pueden desplazar los jugadores, osea se delimita el campo de juego.
El "struct poke_dato", lo utilizo para almacenar las posiciones de los pokemons, su nombre y sus caracteristicas almacenadas en el "struct pokemon" implementado en el tp1.
El "struct pokes" se utiliza para alamcenar los cuatro pokemons que los jugadores van a tener disponibles para capturar en el tablero de juego, almacenando 4 structs poke_dato en el mismo.
El "struct poke_spawn" lo utilizo para facilitar la implementacion de un patron de aparicion de pokemons almacenando sus propiedades y su posicon definida.
El "struct jugador" contiene la posicion actual del juagdor en el campo de juego, los pokemones que van a aparecer en el mismo, una pila con todos los pokemons que el jugador va capturando y una cola que contiene el orden de aparicion de los pokemons que es igual para ambos jugadores.
El "struct juego" almacena ambos jugadores, el tiempo de juego restante, la semilla utilizada para establecer el patron de aparicion de pokemons, otra semilla que define el patron de aparicion inicial de los primeros 4 pokemons, una lista con todos los pokemons del juego y las colas de combinaciones de ambos jugadores.

### conversor_jugador_2
Es una funcion simple que adapta las posiciones del eje x de los pokemons del jugador 2 para que se muestren correctamente en el tablero.
(la funcion mini_conversor_jugador_2 cumple la misma funcion)

### crear_vector
Crea un vector a partir de una semilla del cual se van a tomar sus digitos para poder estabecer el patron de aparicion.

### crear_cola_spawn
Crea las colas de aparicion de ambos jugadores utilizando la funcion crear_vector y sacando los datos de los pokemons de la lista de pokemons del juego.

### destruir_cola_spawn
Se asegura de liberar toda la memoria asignada en la funcion de creacion de las colas de aparecion evitando perdida de memoria.

### siguiente_pokemon 
Cuando se captura a un pokemon se llama a esta funcion para que tome el siguiente pokemon en la cola de aparicion del jugador y lo reemplce en el lugar del pokemon recien capturado con sus nuevas propiedades y posicion. Si este coincide con el tipo de pokemon de la cola de combinacion del jugador el mismo de elemina de la cola devolviendole al jugador un punto.
Todos los pokemon capturados se encolan en la cola de combinaciones del jugador rival. Si se acaba la cola de aparicion del jugador se crea una nueva igual a la anterior y se llama de nuevo a la funcion para que continue el juego.

### pokemon_capturado
La funcion apila al pokemon capturado en la pila de capturas del jugador y hace una llamada a la funcion siguiente pokemon para continuar con el proceso de captura y aparicion de nuevo pokemon.

### captura_pokeon
La funcion hace un chequeo constante de las posiciones de los jugadores y sus pokemons en el campo de juego, ya que en caso de que se encuentren en la misma posicion el pokemon resulta capturado y se debe comenzar con el proceso de captura pokemon llamando a la funcion pokemon_capturado.

### inicializar
Inicializa los campos del struct pokes de ambos jugadores.

### liberaro_memoria_poke_dato
Libera la memoria asignada por la funcion "inicializar"

### asignacion_pokemon_nombre
Toma el nombre del pokemon en la posicion deseada en la lista de pokemons del juego

### asignacion_pokemons
Tomando la semilla del juego que establece las posiciones de los 4 pokemons iniciales de cada jugador haciendo llamadas a la funcion asignacion_pokemon_nombre para obtener el pokemon que va a aparecer en esa posicion.
Ambos son iguales para los 2 jugadores.

### seleccion_pokemon
Transforma la semilla en un vector para poder separar sus digitos y luego hacer llamadas a la funciones de aparicion utilizando estos digitos para que ambas sean iguales para ambos jugadores.

### color_iniciales
Da color a las iniciales de los pokemons mostrados por pantalla segun su tipo

### actualizar_pantallas
Es la funcion principal del display del campo de juego de los jugadores que dibuja el mismo y se encarga de posicionar correctamente a ambos pokemons y a los mismos jugadores.

### ultima_cap_aux
Da color al texto mostrado por consola del ultimo pokemon capturado de cada jugador teniendo en cuenta su tipo.

### ultima_captura
Obtiene el ultimo pokemon capturado del jugador viendo el tope de la pila de pokemons capturados del mismo y llama a su funcion auxiliar ultima_cap_aux para mostrar por consola el mimso con su color correspondiente.

### pasaje_tipo_poke
Devuelve el tipo del pokemon transformado en caracteres.

### tipo_ansi
Se utiliza para mostrar por consola el tipo del pokemon con el color correcto dependiendo de su tipo.

### tipo_ultima_captura
Cumple la misma funcion que "ultima_captura" pero hace una llamada a la funcion tipo_ansi pasandole como parametro el tipo del pokemon y poder mostrar correctamente el mismo.

### logica_del_juego
Se encarga del funcionamiento principal del juego, es aquella que permite el desplazamiento de los jugadores y limita el mismo definiendo un campo de juego para ambos. Ademas se encarga de mostrar todo lo que debe aparecer por consola con ayuda de funciones auxiliares y de mantener el control de las capturas pokemon con la funcion auxiliar adecuada "captura_pokemon". Tambien se encarga de ver cuendo un jugador gana terminar el juego y permitir una salida anticipada del mismo por medio de la letra "q".
Si ningun jugador gana y no se sale anticipadamente el juego termina cuando las iteraciones_restantes es decir el tiempo de juego llega a 0 y termina el mismo.

### alistar_pokemons
Es una funcion auxiliar utilizada por "pokedex_iterar_pokemones" implementada en el tp1 que permite la insercion de los pokemons en la lista de pokemons del juego.
devuelviendo true si fue posible y false si no lo fue.

### guardado_pokeomons
Toma la lista del juego y la pokedex ya creada para hacer una llamada a la funcion "pokedex_iterar_pokemones" utilizanod la funcion "alistar_pokemons" para poder insertar en la lista del juego todos los pokemons que se encuentran almacenados en la pokedex.

### play
Se encarga de crear e inicializar todas las estructuras necesarias para el funcionamiento correcto del juego, obteniendo por referencia una semilla, que si esta es 0 se genera una aleatoria y en base a la misma se seleccionan los pokemons, en caso de que exista una semilla definida se utiliza la misma para seleccionar los pokemons.
Esta funcion invoca a la funcion "game_loop" que se encarga de ser el motor de juego pasandole como referencia la funcion de "logica_del_juego" y el mismo struct del juego creado en esta funcion.
Luego se encarga de liberar correctamente toda la memoria asignada ya sea en colas, pilas, pokedex, listas o los distintos structs utilizados durante el juego incluyendo el mismo.

### limpiar_bufer
Es una funcion simple que limpa el buffer de entrada (stdin) para poder ingresar los datos en el menu correctamente y no existan errores en el ingreso de instrucciones.

### play_random
Llama a la funcion play con la semilla 0 indicando que se debe de crear una semilla aleatoria. Esta funcion es utilizada para generar un juego con semilla random.
(la semilla altera la posicion inicial de los pokemons y que pokemons aparecen).

### play_preset
Solicita el ingreso de una semilla la cual va a ser utilizada en la funcion "play" lo que nos permite utilizar una posicion predefinida de los pokemons y cuales pokemons aparecen.
La semilla debe de ser de al menos 9 digitos si se ingresa una mas pequeña se disminuye la cantidad de pokemons que aparecen inicialmente pero tambien funciona de esa forma.

### funcion_print
Hace un print de todos los campos del pokemon deseado.

### busco_por_id
Busca que el id de un pokemon coincida con el id pedido y llama a la funcion_print si esto se cumple mostrando el mimso.

### busco_por_nombre
Cumple el mismo objetivo que la funcion anterior pero buscando que el nombre del pokemon coincida con el nombre pedido invocando a la funcion_print si se encuentra para mostrar el mismo.

### mostar_pokemons
Llama a la funcion_print cada vez que es invocada mostranod todos los pokemons de la pokedex.

### ingreso_nombre_id_poke
Le permite al usuario ingresar por consola el nombre o el id del pokemon que desea buscar devolviendo el mismo.

### buscar_pokemon_name 
Se encarga de llamar a la funcion de iteracion de la pokedex y recivir el nombre pedido para poder encontrar el pokemon que buscamos y mostarlo por pantalla si se encuentra.

### buscar_pokemon_id 
Cumple la misma funcion que "buscar_pokemon_name" solo que utiliza el id que recive para encontrar al pokemon deseado.

### mostrar_pokemones_nombre
Mustra todos los pokemones ordenados por nombre que se encuentran en la pokedex utilizando la funcion de iteracion de pokemones y la funcion mostrar_pokemon

### menu_buscar
Funcion que genera el submenu de busqueda de pokemons utilizando las funciones del tda menu con los parametros deseados.

<div >
<img width="30%" src="img/menuBuscar.png">
</div>

### menu_mostar
Es una funcion que genera el submenu para mostar los pokemons utilizando el tda menu creado para poder mostrar los pokemones en el sentido deseado.

<div >
<img width="30%" src="img/menuMostrar.png">
</div>

### menu_principal
Se encarga de generar el menu principal del juego utilizando el tda menu pasando los parametros deseados para el funcionamiento correcto del mismo y haciendo posible seleccionar el comando que deseamos utilizar en esta implementacion.

<div >
<img width="30%" src="img/menuPrincipal.png">
</div>

### main
Llama a la funcion "menu_principal" para iniciar el menu principal del juego.




## Imagenes del juego en consolas distintas
<div >
<img width="30%" src="img/juego.png">
</div>
<div>
<img width="30%" src="img/juego2.png">
</div>


# TDA menu

Utilizo dos structs en esta implementacion, el struct MenuItem que contiene lo necesario para cada item dentro del menu como puede ser su clave, el nombre del item, una funcion que va a ser llamada cuando se seleccione el item y un contexto adicional.
El struct menu por otro lado almacena los items que va a almacenar el mismo, su tamanio y su capacidad maxima.

### menu_create
Es una función que realiza una planificación cuidadosa en el manejo de recursos: intenta asignar memoria para la estructura y su arreglo interno, comprueba posibles errores en cada paso y libera memoria en caso de fallas antes de retornar. 
- complejidad O(n)

### menu_add_item_key
Permite agregar un nuevo elemento a un menú dinámico que gestiona internamente un arreglo de elementos.
Verifica si el arreglo interno está lleno comparando size con cap. Si es necesario, duplica la capacidad usando realloc para asegurar espacio adicional.
Utiliza la siguiente posición libre en el arreglo para insertar el nuevo elemento, incrementando inmediatamente el contador de elementos.
Transforma la clave a mayúsculas para garantizar uniformidad, duplica la etiqueta mediante my_strdup para manejar correctamente la memoria y asigna la función de acción y el contexto correspondientes.
Retorna true si la asignación de la etiqueta fue exitosa, o false en caso de error durante la realineación o asignación de memoria.
- Complejidad O(n)

### menu_run_key
Permite mostrar un menú, leer la entrada del usuario y ejecutar la acción asociada a la opción seleccionada, o salir si se elige la opción de retorno.
La función imprime en consola un encabezado (por ejemplo, "--- Menú ---") y enumera cada elemento del menú, mostrando su clave (carácter) y etiqueta. Además, se añade una opción de salida utilizando el carácter pasado como parámetro (key).
Se utiliza getchar() para obtener la opción introducida por el usuario. En caso de llegar a un fin de archivo (EOF), la función retorna false. Luego, con un bucle se descartan los caracteres de espacio, garantizando que se procese la primera entrada no vacía, y se convierte esta entrada a mayúscula para mantener la consistencia.
Dentro de un bucle (que en la práctica se ejecuta una sola iteración, ya que siempre se retorna un resultado), la función:
- Comprueba si el carácter introducido coincide con la opción de salida (tras convertirla a mayúscula). De ser así, muestra un mensaje de salida (por ejemplo, "Saliendo...") y retorna false.
- Recorre la lista de elementos del menú. Si encuentra un elemento cuya clave coincide con la entrada, ejecuta la acción asociada al elemento mediante la llamada a m->items[i].action(m->items[i].ctx) y retorna true.
- Si la entrada no corresponde a ninguna opción válida, imprime el mensaje "Opción inválida." y retorna true.
La función retorna true si se ejecuta una acción (o si se notifica una opción inválida) o false si se elige salir (o si ocurre un EOF).
- Complejidad O(n)

### menu_destroy
Libera toda la memoria asignada para el funcionamiento del menu.
- Complejidad O(n)

---

## Respuestas a las preguntas teóricas

1) TDAs utilizados
   1. TDA cola, fue utilizado para ordenar el orden de aparicion de los pokemons preestablecido cuando se inicia el juego para ambos jugadores, ademas almacena las combinaciones de pokemons de ambos jugadores permitiendo agregar los pokemons que agrega el rival a lo ultimo de la cola y eliminando el que esta al frente si es correcta su eliminacion. Me parecio lo mejor utilizar el tda cola ya que permite almacenar una variedad de pokemones permitiendo solo el acceso al que se encuentra en el frente de la cola y siempre que se agrega un pokemon se agrega al final sin alterar el orden lo que resulta esencial para mantener un orden correcto de aparicion y de gestion del sistema de combinaciones de pokemons.
   2. TDA pila, fue utilizado para almacenar todos los pokemons que los jugadores van capturando, de esta forma siempre puedo acceder facilmente al ultimo pokemon capturado que siempre se va a encontrar en el tope de la pila, como siempre que necesito acceder a un pokemon capturado solo necesito el ultimo me parecio la mejor opcion almacenarlos en una pila.
   3. TDA lista, fue utilizado para almacenar todos los pokemons de la pokedex del juego, es la mejor opcion ya que permite almacenar todos los pokemons y me permite acceder a cada uno de ellos por medio de su posicion lo que me permitio implementar un sistema de aparicion de los pokemons dependiendo de la semilla del juego, ya que un digito de la semilla es el que especifica el pokemon que va a ser seleccionado de la lista, es decir, su posicion en la lista.
   4. TP1, fue utilizado principalmente para la busqueda y muestra de pokemons, ademas de permitir el manejo de archivos csv para poder crear una pokedex conteniendo todos los pokemones que luego van a ser pasados a la lista de pokemones del juego.
   5. TDA menu, fue utilizado para poder generar un menu de juego y sus submenus correspondientes.
2) TDA menu, oculta los detalles internos de cómo se almacena, maneja y redimensiona el menú. Esto posibilita que el resto del programa interactúe únicamente a través de la interfaz pública, facilitando modificaciones o mejoras futuras sin afectar otras partes del código. Con una interfaz clara (funciones de creación, adición, ejecución y destrucción), el TDA menu puede ser reutilizado en diversos contextos o proyectos, promoviendo un código más limpio y organizado. La función menu_create se encarga de inicializar una instancia del menú, asignando dinámicamente memoria para la estructura y para el arreglo interno de elementos según una capacidad inicial dada. La función menu_add_item_key permite agregar nuevos elementos al menú, cada uno con una clave (por lo general un carácter) que se usará para identificar la opción, una etiqueta descriptiva, una acción (función) a ejecutar al seleccionar la opción y un contexto asociado que puede aportar información adicional durante la ejecución de la acción. La función menu_run_key permite leer una entrada (por ejemplo, una tecla) y, mediante comparación con las claves en el menú, ejecutar la acción asociada al elemento correspondiente. También incluye la funcionalidad de salir del menú o notificar sobre una opción inválida. La función menu_destroy se encarga de liberar todos los recursos asociados al menú, evitando fugas de memoria y asegurando un manejo correcto de la memoria dinámica.
3) TDAs
   1. TDA lista, una lista se refiere a un arreglo que almacena elementos en posiciones contiguas de memoria. Se caracteriza por contar con un acceso directo a cualquier elemento de la misma mediante su indice y contar con memoria contigua es decir los elementos se almacenan uno al lado del otro. Sus principales ventajas son contar con un acceso rapido a cualquier elemento y su sencillez en la implementacion, mientras que sus desventajas serian contar con una dificil insercion o eliminacion en posiciones intermedias, ya que se deben desplazar sobre los elementos, y tener un tamaño fijo o la necesidad de redimensionar la memoria 
   2. TDA cola, la cola es una estructura de datos en la que el primer elemento en entrar es el primero en salir (FIFO) donde sus opereciones distintivas son enqueue(agregar al final) y dequeue(remover desde el frente), se usan principalmente en la planificacion de tareas, manejo de recursos y colas de impresion.
   3. TDA pila, la pila es una estructura de datos en la que el ultimo elemento al entrar es el primero en salir (LIFO) donde sus operciones distintivas son el push(apilado) y el pop(desapilado), las pilas se usan tipicamente en algoritmos de retroceso y en la administracion de llamadas en programas.
4) La principal dificultad principal de este tp fue entender en que situacion era mejor implementar cada uno de los tda sin complicar la resolucion del trabajo lo que me llevo tiempo pero creo haber llegado a una buena implementacion de los demas TDAs. Ademas me presento cierta dificultad el hecho de que los campos de juego de ambos jugadores debian de ser identicos, solucione esta dificultad por medio de una implementacion que me permitia mantener un orden de aparicion de pokemons con ayuda del tda cola y utilizando la semilla para imitar sus posiciones de aparicion. Otra gran dificultad fue la implementacion de el sistema de combinaciones de pokemons de los jugadores que tambien resolvi utilizando el tda cola permitiendo solo acceder al tipo del pokemon que este al frente de la misma siendo este el unico que puede ser eliminado de dicha combinacion. Por ultimo me parecio clave el pasaje de los pokemons almacenados en la pokedex a una lista con ayuda del tda lista, lo que me permitio un muy facil acceso a todos ellos permitiendome seleccionarlos con facilidad. 



 