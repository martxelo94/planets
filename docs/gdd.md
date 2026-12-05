# Documento de diseño de juego

#### Lista de mecánicas
- [ ] [Sistemas solares procedimentales](#id-1)
- [ ] [Planetas esfericos con casillas irregulares](#id-2)
- [ ] [Vista de la galaxia](#id-3)
- [ ] [Economia de recursos](#id-4)
- [ ] [Construccion de asentamientos](#id-5)
- [ ] [Naves espaciales](#id-6)
- [ ] [Combate](#id-7)
- [ ] [Jugadores IA](#id-8)

### Sistemas solares procedimentales {#id-1}
- [x] Config de los astros serializable
- [ ] Estructura jerarquica del sistema solar
- [ ] Varios tipos de astros. Cada tipo con distintas reglas de creacion.
    - [ ] Estrella
        - Emisor de luz
        - Modelo esferico compartido
        - Textura PerlinNoise
    - [ ] Planeta gaseoso
        - Modelo esferico compartido
        - Textura PerlinNoise
    - [ ] Planeta rocoso
        - Modelo tiled sphere unico
        - Textura Voronoi a partir del modelo
        - Altura de los tiles extruida
- [ ] Creacion aleatoria determinable por semilla
- [ ] Editor de sistema solar
#### Notas
    Estoy en la tesitura de separar cada tipo de astro en su propia clase, para así
    reducir el tamaño de las clases solo con lo necesario. El inconveniente es que esto añade complejidad al codigo al añadir potencialmente muchas clases para cada astro. Además hace los tipos de astro más rigidos. ¿Qué diferencia un planeta rocoso de uno gaseoso? Su masa y grosor de la atmosfera. Parametros que los dos tipos de astro comparten. Abandonar el sistema de tipos de astro haria las clases de astros más fluida y permitiría facilitar la implementación de un sistema de terraformación.
    Por otra parte, no tengo ni idea de cómo transiciona un planeta rocoso a uno gaseoso a una estrella. La ciencia no conoce los procesoso fisicos que ocurren con la materia a esas presiones, por lo tanto me es imposible simularlo.
    
### Planetas esfericos con casillas irregulares {#id-2}
### Vista de la galaxia {#id-3}
- [ ] Mostrar las estrellas o astros principales
- [ ] Instance rendering
- [ ] Astros seleccionables
    - [ ] Optimizar seleccion con algoritmo de division de espacios (KD-Tree u Octree)
- [ ] Ampliar a vista de Sistema Solar
### Economia de recursos {#id-4}
### Construccion de asentamientos {#id-5}
### Naves espaciales {#id-6}
### Combate {#id-7}
### Jugadores IA {#id-8}
