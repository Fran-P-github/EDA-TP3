# EDAversi

## Integrantes del grupo y contribución al trabajo de cada integrante

* Juan Ignacio Fogolin Lagares: [contribución]
* Rocco Diaz Parisi
* Santiago Resnik
* Francisco Paredes Alonso

[completar]

## Parte 1: Generación de movimientos válidos y algoritmo de jugada

Se realizaron pruebas exhaustivas para asegurar la funcionalidad eficiente del generador de movimientos, para lograrlo se imprimieron en pantalla las jugadas
elegidas tanto por el jugador como por la inteligencia artificial (la cual inicialmente elige aleatoriamente), aqui hay una recopilacion de 3 partidas:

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

[Enumera aquí las consideraciones que tomaste a la hora de implementar el algoritmo minimax.]

## Parte 3: Poda del árbol

[Justifica por qué el algoritmo minimax de la parte anterior no se completa. Consejo: determina la complejidad computacional.]

## Documentación adicional

[Aquí.]

## Bonus points

[Aquí.]
