<div align="center">

<img src="docs/icon.png" alt="" width="112">

# Blood-Orquestator

**Todas tus consolas en una ventana.**

[![Licencia: MIT](https://img.shields.io/badge/Licencia-MIT-dc1f3a?style=flat-square&labelColor=0a0a0a)](LICENSE)
[![Windows 10 | 11](https://img.shields.io/badge/Windows-10%20%7C%2011-dc1f3a?style=flat-square&labelColor=0a0a0a)](#requisitos)
[![Blood 0.0.28](https://img.shields.io/badge/Blood-0.0.28-dc1f3a?style=flat-square&labelColor=0a0a0a)](https://blood-lang.org)

[Descargar](../../releases/latest) · [Funciones](#funciones) · [Guía](#guía) · [Compilar](#compilar)

[English](README.md) · Español

<img src="docs/demo.gif" alt="Cuatro paneles: se escribe en las consolas, se arrastran los divisores y se mueve una consola de sitio" width="944">

</div>

Blood-Orquestator pone todas tus consolas `cmd` y PowerShell en un mosaico, cada una en su directorio, con
tus notas Markdown al lado. Está pensado para trabajar con agentes de terminal como Claude Code mientras sigues
usando tus otras consolas. Está escrito en [Blood](https://blood-lang.org).

> [!WARNING]
> Es una versión temprana. Blood es pre-alpha y su soporte de Windows es experimental.

## Funciones

- **Un mosaico que se ordena solo.** Las consolas forman filas y columnas según las abres. Arrastra los
  divisores y las cabeceras para dejarlo a tu gusto: los divisores alineados se mueven juntos, y con
  `Shift` mueves solo un tramo.
- **Consolas reales.** Cada panel es `cmd`, Windows PowerShell o PowerShell 7 sobre ConPTY, con colores,
  programas de pantalla completa, mouse, historial, búsqueda y enlaces.
- **Consolas que van y vienen.** Arrastra una fuera para darle su propia ventana, y de vuelta para
  acoplarla. Su programa no se interrumpe.
- **Directorios y nombres.** Guarda los directorios que usas, ponle a cada consola el nombre de su
  proyecto y agrúpalas en pestañas.
- **Visor y editor de Markdown**, con imágenes, vista previa en vivo y un minimapa de todo el documento. Sigue al
  archivo cuando otro programa lo cambia y nunca sobrescribe lo que no has guardado.
- **Nada se detiene.** Las consolas siguen mientras mueves la ventana o cambias su tamaño.
- **Sangre líquida en ASCII** detrás del texto, adaptada de la simulación de blood-lang.org. Sigue al
  mouse, salpica con un clic y se puede apagar.
- **Inglés y español.**

<table>
<tr>
<td><img src="docs/mosaic.png" alt="Nueve consolas en mosaico con tamaños a medida"></td>
<td><img src="docs/document.png" alt="Dos consolas junto a un documento Markdown"></td>
</tr>
</table>

## Instalar

Descarga el archivo desde [Releases](../../releases/latest), extráelo y ejecuta
`blood-orquestator.exe`. No hay que instalar nada.

### Requisitos

- Windows 10 u 11 de 64 bits con Direct3D 12
- Un procesador con AVX2, como casi todos desde 2013
- [Microsoft Visual C++ Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe), que muchos
  programas ya instalan

El programa no está firmado, así que SmartScreen puede avisarte la primera vez. Cada versión incluye un
SHA-256 para comprobar la descarga.

## Guía

```sh
blood-orquestator.exe                               # empieza vacío
blood-orquestator.exe C:\proyecto C:\otro notas.md  # abre cada uno en un panel
bo                                                  # una consola aquí, en la ventana ya abierta
```

| Acción | Cómo |
|---|---|
| Abrir una consola | **+ consola** y escribe la ruta o pulsa *examinar*. Con doble clic en la ruta la seleccionas entera |
| Abrir una consola desde otra terminal | Escribe `bo` en cualquier carpeta, en una terminal o en la barra de direcciones del Explorador, y se abre en la ventana que ya está abierta, o en una nueva. `bo C:\proyecto notas.md` abre esos en su lugar. Antes, pulsa una vez *añadir al PATH* en los ajustes |
| Abrir un directorio guardado | Clic en su nombre; `↗` lo abre en otra pestaña |
| Cambiar tamaños | Arrastra un divisor: los alineados se mueven juntos. En un cruce mueves los dos ejes. Con `Shift` mueves solo el tramo que tocas |
| Igualar tamaños | Doble clic en el divisor |
| Mover un panel | Arrastra su cabecera. Cerca de un lado divide ese panel; en el centro los intercambia; en el borde de la ventana ocupa toda la fila o columna |
| Volver al mosaico | `▦` |
| Nombrar una consola | Doble clic en su cabecera, o `✎`. Si su directorio está guardado, también cambia en la lista |
| Soltar una consola | Arrastra su cabecera fuera de la zona de paneles, por ejemplo hacia la barra de pestañas, o pulsa `⇱` |
| Devolverla | Arrastra su ventana sobre la principal, o pulsa `⇲`. Con `Ctrl` se queda suelta |
| Editar un Markdown | `✎` en su cabecera o `Ctrl+E`; otra vez para volver a la vista previa. `●` indica cambios sin guardar, y **guardar** o `Ctrl+S` los guarda |
| Abrir un Markdown | Suéltalo sobre la ventana desde el Explorador, pulsa **+ md** o haz clic en él en la barra lateral. Una carpeta soltada abre una consola en ella |
| Recorrer un documento | Pulsa o arrastra el minimapa, o usa la rueda |
| Copiar y pegar | `Ctrl+C` con texto seleccionado y `Ctrl+V`, o clic derecho. `Ctrl+A` selecciona todo lo de la consola |
| Llevar una lista de tareas | La pestaña **tareas**, siempre la primera. Haz clic en una tarea para completarla y márcala *urgente* para ponerla arriba. Crea proyectos para agruparlas y haz clic en uno para añadirle tareas. Las consolas siguen detrás |
| Abrir una consola como administrador | **+ consola**, escribe la ruta y pulsa *como administrador*. Se abre en otra ventana, marcada `ADMIN` |

<details>
<summary><b>Atajos de teclado</b></summary>

| Atajo | Acción |
|---|---|
| `Ctrl+Shift+N` / `Ctrl+Shift+E` | Otra consola en el mismo directorio, en el mosaico / debajo de esta |
| `Ctrl+Shift+G` | Ordenar en mosaico |
| `Ctrl+Shift+R` | Cambiar el nombre |
| `Ctrl+Shift+O` | Abrir una consola en otra ruta |
| `Ctrl+Shift+S` | Guardar el directorio |
| `Ctrl+Shift+M` | Abrir un Markdown |
| `Ctrl+E` | Editar el documento, o volver a la vista previa |
| `Ctrl+S`, `Ctrl+Z`, `Ctrl+Y` | Guardar, deshacer y rehacer en el editor |
| `Ctrl+Shift+W` | Cerrar el panel |
| `Ctrl+Shift+←` / `Ctrl+Shift+→` | Panel anterior / siguiente |
| `Ctrl+Shift+T`, `Ctrl+Tab` | Nueva pestaña, cambiar de pestaña |
| `Ctrl+A` | Seleccionar todo el texto de la consola o del documento |
| `Ctrl+Shift+K` | Mostrar u ocultar las tareas |
| `Ctrl+Shift+F` | Buscar en la consola |
| `Ctrl+Shift+B` / `Ctrl+Shift+L` | Mostrar u ocultar la sangre / la barra lateral |
| `Ctrl+,` | Ajustes |
| `Ctrl++`, `Ctrl+-`, `Ctrl+0` | Tamaño de letra |

</details>

### Tus cambios están a salvo

Cerrar un documento, su pestaña o la ventana con cambios sin guardar pide confirmación. Si otro
programa, como un agente, cambia el archivo mientras tienes cambios sin guardar, tu texto se queda
como está y al guardar se te avisa antes de sobrescribir la otra versión. Sin cambios pendientes, el
editor sigue al archivo, y `Ctrl+Z` recupera el texto anterior. Los archivos conservan sus saltos de
línea.

### Ajustes

La tuerca al pie de la barra lateral, o `Ctrl+,`:

| Ajuste | Qué hace |
|---|---|
| Idioma | Inglés o español |
| Consolas nuevas con | `cmd`, PowerShell o PowerShell 7: las que tengas en tu equipo. También puedes elegir al abrir una consola, y cada carpeta guardada recuerda la suya |
| Animación de sangre | Enciende o apaga el fondo |
| Animación sin foco | Fotogramas por segundo de la sangre mientras usas otra ventana, de 0 (en pausa) a 24. Por defecto, 8 |
| No pausar al mover | El programa mueve sus propias ventanas, porque Windows lo pausa mientras las arrastras. Al soltar una ventana en un borde de la pantalla se sigue acoplando: arriba maximiza, a los lados ocupa la mitad y en las esquinas un cuarto. Apágalo para recuperar el acople de Windows, con su vista previa y sus diseños |
| Opacidad de la ventana | Del 70 % al 100 %. Por defecto, 98 %. Solo los fondos se vuelven translúcidos |
| Administrador | Abre otra ventana como administrador, y con ella todas sus consolas. Esta se queda como está |
| Comando `bo` | Escribe `bo.cmd` en `%LOCALAPPDATA%\Blood-Orquestator\bin` añade esa carpeta a tu PATH de usuario y lo registra para la barra de direcciones del Explorador. Las terminales que abras después lo conocen. Si mueves el programa, púlsalo otra vez |
| Buscar actualizaciones | Pregunta a GitHub si hay una versión nueva al abrir el programa y cada 6 horas. Tú eliges actualizar u omitir esa versión. La descarga se comprueba con su SHA-256, y la versión nueva empieza la próxima vez que abras el programa. Apagado, el programa nunca contacta con GitHub por su cuenta |

Los ajustes están en `%APPDATA%\Blood-Orquestator\config.json`, y las tareas al lado, en `tasks.json`. Para `cmd` se usa el programa de la
variable `COMSPEC`, normalmente `cmd.exe`.

## Rendimiento

Medido en un solo equipo el 30 de diciembre de 2026, con ventana de 1280×780. Los resultados cambian según el equipo:

| Prueba | Resultado |
|---|---|
| 4 consolas en reposo, sangre apagada | menos del 0,5 % de un núcleo |
| 4 consolas en reposo, sangre encendida | ~9 % de un núcleo |
| Memoria con 4 consolas | 125 MB |
| Simular y convertir a texto un fotograma de sangre | 1,8 ms |
| Cerrar la ventana con 6 consolas | 0,07 s |
| 9 consolas en reposo, sangre encendida | ~10 % de un núcleo, 129 MB |
| Pasar una consola a su propia ventana | 35 ms |

## Cómo está hecho

Cada paquete de `src/` tiene una sola responsabilidad, y casi todos son funciones puras que se prueban sin
ventana ni procesos.

| Paquete | Qué hace | Qué toca del sistema |
|---|---|---|
| `layout` | Pestañas, mosaico, divisores y acople | nada |
| `fluid` | Simula la sangre y la convierte en caracteres | nada |
| `markdown` | Convierte Markdown en texto y cajas con posición | nada |
| `editor` | Texto, cursor, selección, deshacer y ajuste de línea | nada |
| `minimap` | El documento reducido a barras y cómo se desplaza | nada |
| `theme` | Paleta y estilos | nada |
| `words` | Los textos en cada idioma | nada |
| `store` | Ajustes, y lectura y guardado de documentos | archivos |
| `console` | `Session` es el proceso; `Screen`, lo que muestra | procesos |
| `platform/win` | Diálogos, Explorador, barra de título y posición de las ventanas | Win32 |
| `app` | Une todo: modelo, vista, entrada y bucle | elige las capas |

Cada ventana es un `Host`; `fleet.blood` las coordina y pasa las consolas de una a otra. La vista solo dibuja el modelo y envía mensajes; `actions.blood` los lleva a cabo. Lo que depende
del sistema está detrás de un `service` (`Settings`, `Desktop`, `TitleBar`, `Screens`), así que llevarlo a otra
plataforma es escribir otra `layer`.

El código en Blood no usa `std.Unsafe`. El único C propio está en `src/platform/win/native`: los
diálogos de Windows, que son COM, y la posición del puntero y de las ventanas.

Para añadir un idioma basta otro valor de `Words` en `src/words/words.blood`: el compilador avisa si falta
algún texto.

## Compilar

Necesitas [Blood 0.0.28](https://github.com/anomalyco/blood/releases), LLVM (`clang` y `lld-link`) y las
Visual Studio Build Tools con el SDK de Windows. La primera vez, Blood descarga los paquetes que fija
`package.lock`.

```sh
blood build orquestator.app.main -o blood-orquestator.exe
blood test
```

`pwsh -File tools/release.ps1` revisa, prueba, compila y empaqueta una versión en `dist/`. En
[CONTRIBUTING.md](CONTRIBUTING.md) se explica cómo participar y en [CHANGELOG.md](CHANGELOG.md) qué
cambió (ambos en inglés).

## Límites conocidos

- Las consolas sueltas siempre las mueve el programa, así que se acoplan a los bordes de la pantalla
  sin vista previa.
- Al cerrar la ventana principal, las consolas sueltas siguen abiertas, pero ya no se pueden acoplar.
- La búsqueda y el aviso al pegar varias líneas vienen de la librería de terminal y solo están en
  inglés.
- La vista previa de Markdown muestra las imágenes de tu disco, pero no las de internet, para que abrir
  un documento nunca contacte con nadie; esas se abren con un clic. No admite SVG y los GIF no se mueven.
- Windows no deja que una consola sea de administrador dentro de una ventana que no lo es, así que van en
  otra. En esa ventana no se pueden soltar archivos desde el Explorador.
- `Ctrl+A` ya no llega al programa de la consola; `Inicio` suele hacer lo mismo ahí.
- En la vista previa no se puede seleccionar texto; en el editor sí.
- Solo se editan archivos UTF-8 de hasta 4 MB. El editor no tiene búsqueda.
- Las consolas abiertas no se restauran al volver a abrir el programa.
- El directorio actual se conoce por el prompt de `cmd` y de PowerShell. Otras shells abiertas dentro
  de ellas deben anunciarlo con OSC 7 u OSC 9;9.

## Licencia

[MIT](LICENSE). La simulación de sangre y las bibliotecas de Blood conservan sus avisos en
[THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

Es un proyecto independiente, sin relación con Blood ni con sus autores.
