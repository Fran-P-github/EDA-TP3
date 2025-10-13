# EDAversi

## Integrantes del grupo y contribución al trabajo de cada integrante

* Juan Ignacio Fogolin Lagares: detección de jugadas posibles
* Rocco Diaz Parisi: mejora de recorrido de arbol
* Santiago Resnik: optimización en criterios de jugadas y ReadMe
* Francisco Paredes Alonso: minimax


## Parte 1: Generación de movimientos válidos y algoritmo de jugada

Se realizaron pruebas exhaustivas para asegurar la funcionalidad eficiente del generador de movimientos, para lograrlo se imprimieron en pantalla las jugadas
elegidas tanto por el jugador como por la inteligencia artificial (la cual inicialmente elige aleatoriamente). 
Luego, hicimos que se fijara todas las posibilidades de jugadas posibles, y la cantidad de piezas que ganaba / perdia haciendolo. 
De todas las posibilidades, elije la que mayores piezas gana o menores pierde.


## Parte 2: Implementación del motor de IA

Para hacer la implementación del minimax, primero teníamos que generar el arbol del juego, con las posibles jugadas. 
En un principio pensamos generarlo mediante un recorrido DFS pre-orden, pero tuvimos un inconveniente con la generación 
de ramas (unicamente generaba nodos hacia la izquierda y se gastaban todos los nodos maximos en una sola jugada)
Luego, lo modificamos para que sea de recorrido BFS, haciendo que equitativamente entre a todas las posibles jugadas y sus ramificaciones. 
Para hacer esto posible, utilizamos una queue.

## Parte 3: Poda del árbol

El algoritmo minimax no se completa porque la complejidad computacional crece a medida que el arbol es más grande.

Igualmente, para oprtimizar el consumo de memoria limitamos la cantidad de jugadas que analiza ( es decir la cantidad maxima de nodos y de profundidad).

La complejidad computacional del minimax es O(j^p), con j cantidad de jugadas promedio y p la profundidad maxima.


## Bonus Points

Para bonus, lo que hicimos fue implementar la optimización aplha-beta, que hace que no recorra ramas inescesarias del arbol 
(las que no modifican el resultado de la partida).
Con esta implementación, bajamos drasticamente la complejidad computacional a O(j^(p/2)) en el mejor caso. 