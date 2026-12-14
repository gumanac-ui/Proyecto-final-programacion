PROYECTO UNO C++
Gustavo Andres Umaña Correa
Índice 
1.¿Qué es el proyecto?
2.Requisitos para compilar y ejecutar
3.como se juega
4.¿Qué archivos genera y cuáles son sus funciones principales?

1. ¿Qué es el proyecto?
El proyecto consiste en un intento por replicar el funcionamiento y la jugabilidad que ofrece el ya popular juego de uno tratando de mantenerse fiel al mayor número de mecánicas que tiene el juego original, este se juega únicamente entre 3 personas  y tiene mecánicas como generar una baraja, barajar de manera pseudoaleatoria, repartir manos iniciales, guardar el estado total de la partida, validar y procesar jugadas, guardar y cargar partidas entre otras.

2. Requisitos para compilar y ejecutar
Para poder compilar el proyecto se requiere de Dev-C++ con -std=c++11, o                     g++ -std=c++11 uno-cpp.cpp -o uno 

3. ¿cómo se juega?
Al iniciar el programa se presentará primeramente un menú interactivo el cual contendrá 4 opciones
1. Nueva partida (Empieza una partida totalmente nueva)
2. Cargar partida (Empieza una partida desde el punto de guardado que se define dentro de un .txt) 
3. Reglas(Te presenta el listado de reglas)
4. salir(Termina el programa)
Una vez se empieza la partida se te van a enseñar una carta inicial, el turno y al jugador que le corresponde, un pequeño resumen de las características de la última carta en juego y por último tu mano inicial que es con la que te manejas durante el programa.
Una vez visto eso se te pide que ingreses un número entero de entrada este puede corresponder a: 
-Un 0 el cual procederá a robar una carta sumado a jugarla si es válida o a pasar de turno si no lo es,
-Un número mayor a cero y menor o igual al número de cartas de tu mano, que representa el número de la carta que quieres jugar, esta jugada se validará y se va aceptar o rechazar dependiendo de la validación
Una vez tu jugada sea hecha el turno pasará al siguiente jugador hasta que uno de los tres finalmente se quede sin cartas lo que lo validará como ganador.

4. ¿Qué archivos genera y cuáles son sus funciones principales?
El proyecto genera un único archivo el cual es partidasave.txt dentro de la misma carpeta de donde se ejecuta el programa, este archivo puede interactuar con el código a través de dos funciones principales cada una con su respectiva función auxiliar
siendo cada una de estas funciones
-guardarPartida (para guardar la información de la partida dentro de partidasave.txt) 
-guardarVector{función auxiliar de guardarPartida}(escribe un vector de cartas en el archivo, una carta por línea (color, tipo y número) )
-cargarPartida(para extraer la información de partida save.txt e integrarla al código)
-cargarVector{función auxiliar de cargarPartida}(lee esas líneas y reconstruye las cartas )
Además cabe aclarar que guardarPartida guarda solo al final de cada turno como una especie de autoguardado 
