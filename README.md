# EDAversi

## Integrantes del grupo y contribución al trabajo de cada integrante
	* Juan Ignacio Fogolin Lagares:  
		- Implementacion de funciones fundamentales para el uso basico del juego (getValidMoves(), playMove(), etc)
		- Implementacion del tiempo limite por jugada de la IA.
		- Implementacion de la actualizacion de la UI durante el turno de la IA.
		- Implementacion de la muestra de jugadas posibles.
	* Rocco Diaz Parisi: 
		- Mejora del recorrido de arbol.
		- Documentacion del ReadMe.
		- Documentacion del codigo.
	* Santiago Resnik: 
		- Optimización en criterios de jugadas.
		- Documentacion del ReadMe.
		- Documentacion del codigo.
	* Francisco Paredes Alonso: 
		- Implementacion de la generacion del arbol.
		- Implementacion del algoritmo minimax.
		- Implementacion del algoritmo alpha-beta.


## Parte 1: Generación de movimientos válidos y algoritmo de jugada

Se realizaron pruebas exhaustivas para asegurar la funcionalidad eficiente del generador de movimientos, para lograrlo se imprimieron en pantalla las jugadas
elegidas tanto por el jugador como por la inteligencia artificial (la cual inicialmente elige aleatoriamente). 
Luego, hicimos que se fijara todas las posibilidades de jugadas posibles, y la cantidad de piezas que ganaba / perdia haciendolo. 
De todas las posibilidades, elije la que mayores piezas gana o menores pierde. Aqui hay 3 partidas de ejemplo en las que se recopilaron las impresiones en consola:

```
Primera partida:

Human plays: {3, 2}
AI moves:    {2, 4}
Human plays: {2, 5}
AI moves:    {2, 6}
Human plays: {1, 6}
AI moves:    {4, 2}
Human plays: {2, 3}
AI moves:    {1, 4}
Human plays: {5, 4}
AI moves:    {6, 4}
Human plays: {3, 5}
AI moves:    {3, 6}
Human plays: {4, 6}
AI moves:    {4, 7}
Human plays: {7, 4}
AI moves:    {2, 7}
Human plays: {0, 4}
AI moves:    {2, 2}
Human plays: {2, 1}
AI moves:    {0, 7}
Human plays: {0, 6}
AI moves:    {5, 7}
Human plays: {1, 3}
AI moves:    {4, 5}
Human plays: {5, 2}
AI moves:    {3, 1}
Human plays: {5, 3}
AI moves:    {5, 5}
Human plays: {3, 0}
AI moves:    {5, 1}
Human plays: {6, 2}
AI moves:    {0, 5}
Human plays: {5, 6}
AI moves:    {6, 3}
Human plays: {1, 1}
AI moves:    {1, 0}
Human plays: {3, 7}
AI moves:    {6, 6}
Human plays: {5, 0}
AI moves:    {4, 1}
Human plays: {6, 7}
AI moves:    {0, 3}
Human plays: {4, 0}
AI moves:    {0, 0}
Human plays: {1, 2}
AI moves:    {6, 1}
Human plays: {1, 7}
AI moves:    {7, 5}
Human plays: {1, 5}
AI moves:    {0, 2}
Human plays: {7, 0}
AI moves:    {7, 3}
Human plays: {7, 1}
AI moves:    {7, 2}
Human plays: {7, 6}
AI moves:    {7, 7}
Human plays: {6, 5}
AI moves:    {6, 0}
Human plays: {0, 1}
AI moves:    {2, 0}
-------------------

Segunda partida:

Human plays: {3, 2} 
AI moves:    {2, 4}	
Human plays: {1, 5} 			
AI moves:    {4, 2}				
Human plays: {5, 1} 			
AI moves:    {2, 3}		  		
Human plays: {3, 5}				
AI moves:    {4, 5}				
Human plays: {5, 5}				
AI moves:    {5, 6}				
Human plays: {5, 4}				
AI moves:    {6, 3}				
Human plays: {5, 3}				
AI moves:    {6, 5}				
Human plays: {5, 7}				
AI moves:    {4, 7}				
Human plays: {4, 6}				
AI moves:    {3, 6}				
Human plays: {2, 6}				
AI moves:    {1, 3}				
Human plays: {0, 3}				
AI moves:	 {5, 2}				
Human plays: {2, 5}				
AI moves:    {5, 0}				
Human plays: {7, 2}				
AI moves:    {3, 1}				
Human plays: {4, 1}				
AI moves:    {6, 7}				
Human plays: {7, 6}				
AI moves:    {6, 1}				
Human plays: {6, 6}				
AI moves:    {0, 6}				
Human plays: {7, 0}				
AI moves:    {7, 7}				
Human plays: {2, 0}				
AI moves:    {2, 2}				
Human plays: {2, 1}				
AI moves:    {1, 6}				
Human plays: {3, 7}				
AI moves:    {3, 0}				
Human plays: {0, 7}				
AI moves:    {6, 2}				
Human plays: {1, 4}				
AI moves:    {6, 0}				
Human plays: {6, 4}				
AI moves:    {0, 5}				
Human plays: {1, 2}				
AI moves:    {2, 7}				
Human plays: {1, 7}				
AI moves:    {0, 2}				
Human plays: {0, 1}				
AI moves:    {7, 5}				
Human plays: {0, 4} 			
AI moves:    {4, 0}				
Human plays: {7, 1}				
AI moves:    {1, 0}				
Human plays: {0, 0}				
AI moves:    {7, 4}				
Human plays: {7, 3}				
AI moves:    {1, 1}
-------------------

Tercera partida

Human plays: {4, 5}
AI moves:    {5, 5}
Human plays: {6, 5}
AI moves:    {6, 6}
Human plays: {6, 7}
AI moves:    {7, 7}
Human plays: {5, 4}
AI moves:    {5, 3}
Human plays: {5, 2}
AI moves:    {5, 7}
Human plays: {6, 4}
AI moves:    {7, 5}
Human plays: {7, 6}
AI moves:    {5, 1}
Human plays: {6, 1}
AI moves:    {7, 1}
Human plays: {6, 3}
AI moves:    {7, 3}
Human plays: {3, 2}
AI moves:    {3, 6}
Human plays: {6, 2}
AI moves:    {3, 5}
Human plays: {5, 6}
AI moves:    {4, 2}
Human plays: {5, 0}
AI moves:    {2, 2}
Human plays: {7, 2}
AI moves:    {4, 1}
Human plays: {3, 1}
AI moves:    {2, 5}
Human plays: {2, 6}
AI moves:    {1, 6}
Human plays: {2, 4}
AI moves:    {1, 5}
Human plays: {0, 5}
AI moves:    {4, 0}
Human plays: {6, 0}
AI moves:    {1, 4}
Human plays: {2, 0}
AI moves:    {3, 0}
Human plays: {0, 7}
AI moves:    {2, 3}
Human plays: {4, 6}
AI moves:    {7, 4}
Human plays: {1, 1}
AI moves:    {7, 0}
Human plays: {1, 3}
AI moves:    {4, 7}
Human plays: {2, 1}
AI moves:    {0, 4}
Human plays: {0, 2}
AI moves:    {2, 7}
Human plays: {1, 2}
AI moves:    {0, 3}
Human plays: {3, 7}
AI moves:    {1, 0}
Human plays: {0, 0}
AI moves:    {1, 7}
Human plays: {0, 6}
AI moves:    {0, 1}
```

## Parte 2: Implementación del motor de IA

Para hacer la implementación del minimax, primero teníamos que generar el arbol del juego, con las posibles jugadas. 
En un principio pensamos generarlo mediante un recorrido DFS pre-orden, pero tuvimos un inconveniente con la generación 
de ramas (unicamente generaba nodos hacia la izquierda y se gastaban todos los nodos maximos en una sola jugada)
Luego, lo modificamos para que sea de recorrido BFS, haciendo que equitativamente entre a todas las posibles jugadas y sus ramificaciones. 
Para hacer esto posible, utilizamos una queue.

## Parte 3: Poda del árbol

El algoritmo minimax no se completa porque la complejidad computacional crece a medida que el arbol es más grande.

Igualmente, para oprtimizar el consumo de memoria limitamos la cantidad de jugadas que analiza (es decir la cantidad maxima de nodos y de profundidad).

La complejidad computacional del minimax es O(j^p), con j cantidad de jugadas promedio y p la profundidad maxima.


## Bonus Points

### Alpha-beta

Para bonus, lo que hicimos fue implementar la optimización aplha-beta, que evita recorrer ramas inescesarias del arbol 
(las que no modifican el resultado de la partida).
Con esta implementación, bajamos drasticamente la complejidad computacional a O(j^(p/2)) en el mejor caso. 

## Muestra de jugadas posibles

Implementamos una funcionalidad que permite mostrar las jugadas disponibles para el jugador actual (mostrandolas como fichas rojas) en un instante de la partida determinado.