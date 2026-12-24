Una fuente para OBS que genera patrones estáticos o animados mediante un shader GPU, pensada para usarse como fondos o superposiciones.
---

## INFORMACIÓN GENERAL
IMPORTANTE: HACER DOBLE CLIC EN EL MANEJADOR DE DESPLAZAMIENTO DE LA PROPIEDAD DEVUELVE A ESTA A SU POSICIÓN POR DEFECTO.

### SISTEMA DE PRESETS
- Desplegable "Preset": "Ninguno" + 6 presets de fábrica (Cielo estrellado, Laberinto, Lluvia, Luces disco, Nieve, Panal) + los presets que guardes como usuario.
- Botones: "Exportar preset", "Importar preset", "Eliminar preset".
    - Los presets son archivos JSON: se exportan e importan desde cualquier carpeta.
    - "Eliminar preset" sólo aparece con un preset de usuario seleccionado; los de fábrica no se pueden borrar ni sobrescribir.

### FONDO
- "Pintar fondo": Color y opacidad propios. Si está apagado, el fondo es transparente.

### FORMAS
- 10 tipos de forma:
    - Círculo.
    - Cuadrado.
    - Diamante.
    - Cruz.
    - Polígono (3 a 12 lados).
    - Estrella.
    - Línea horizontal.
    - Línea vertical.
    - Imagen personalizada: Archivo de imagen (png · jpg · jpeg · bmp · gif · tga).
    - Fuente de OBS.
- Puedes añadir hasta 8 formas al patrón usando los botones "+ Añadir forma" / "- Quitar forma".

### GEOMETRÍA
- Tamaño.
- Rotación
- Lados del polígono (visible sólo con polígonos).

### ESTILO
- Relleno: Color, opacidad y suavidad de borde.
- Degradado de relleno: 3 formas de degradado (lineal, radial y diamante) con inversión de colores y dirección en grados.
- Grano: Opacidad y tamaño de partícula (ruido sobre el relleno).
- Textura de relleno: Imagen o fuente de OBS superpuesta al relleno de cualquier forma.
- Contorno: Color, degradado (mismas opciones), opacidad y grosor.
- Resplandor (neón): Intensidad y color.
- Sombra: Opacidad, ángulo de la luz, distancia, color y desenfoque (Lineal, dual. radial, gaussiano + cantidad).

### MOVIMIENTO
- Auto-rotación en grados por segundo (positivo o negativo).
- Desplazamiento dentro de la celda: Ninguno, orbital, oleaje, aleatorio, caída, con cantidad y frecuencia.
- Pulso: Intensidad y velocidad.

### VARIACIÓN
- Visibilidad: Ninguna, estática y animada (% de formas ocultas y velocidad).
- Centelleo: Intensidad y velocidad.
- Variación de tamaño, de rotación y de tono (matiz).

### MEZCLADOR (Mezcla las formas dentro del patrón)
- Mezcla: Reparte aleatoriamente cada celda entre las formas (visible sólo con 2 o más formas).
- Opacidad mezcla: Maestro de opacidad de toda la salida.
- Viñeta: Transparencia radial que atenúa sólo las formas hacia las esquinas.
- GENERAL:
    - Rejilla: Cuadrada, escalonada, hexagonal, rombo, polar y aleatoria.
    - Densidad (número de celdas).
    - Simetría (espejo): Sin espejo, izquierda-derecha, arriba-abajo y ambas, con Nº de reflejos (1 a 16; con "Ambas" = N×N copias).
- MOVIMIENTO (global):
    - Desplazamiento: Velocidad, ángulo y tipo (Lineal, triangular, rebote, ease in/out, órbita y aleatorio) con frecuencia.
    - Deriva: Intensidad y velocidad (balanceo suave y continuo del patrón).
    - Mover con audio: elige una fuente de audio y la intensidad.
    - Capa 2 (parallax): una segunda capa del patrón a diferente escala, velocidad y opacidad.
- Botón "Mezclador por defecto" para restablecer todas las propiedades del Mezclador.

### RENDIMIENTO Y VARIOS:
- Scroll continuo sin parpadeos: el patrón se envuelve por celda, de modo que las mezclas, variaciones, visibilidad, centelleo y tono no se re-sorteán en los saltos.
- Interfaz traducida a 9 idiomas: alemán · inglés · español · francés · italiano · japonés · coreano · ruso · chino simplificado.
- Firma del desarrollador con enlaces a las releases y a la web.

![Preset Laberinto](images-readme/laberinto.png)

![Preset Luces disco](images-readme/disco%20retro.png)

![Preset Nieve](images-readme/nieve.png)

![Preset Panal](images-readme/panal.png)
---

## 📜 NOTA PERSONAL
Este plugin es y siempre será GRATIS. Es mi manera de agradecer a la comunidad por todas las contribuciones de las que he aprendido tanto en mis proyectos.
