# ScummVM para Game & Watch (Retro-Go SD)

[English](README.md) | **Español**

Core de [ScummVM](https://github.com/scummvm/scummvm) para la Game & Watch con el firmware
Retro-Go SD de sylverb, versión 2.0.0-rc1 o posterior (o su rama `external_cores`).
La 1.4.1 y anteriores no pueden cargar cores desde `/cores/`.

No incluye juegos ni los incluirá: usa los tuyos.

## Versión actual: v1.0.3

| Fichero | Motor | Versión / id |
|---|---|---|
| `/cores/scummvm.bin` | loader | `L4` |
| `/cores/scummvm/agos.svm` | agos | `1D2895C4` |
| `/cores/scummvm/cge.svm` | cge | `A0673EBD` |
| `/cores/scummvm/cine.svm` | cine | `828CAC98` |
| `/cores/scummvm/cruise.svm` | cruise | `C00A3341` |
| `/cores/scummvm/drascula.svm` | drascula | `C4AC4A0F` |
| `/cores/scummvm/dreamweb.svm` | dreamweb | `2851C0A3` |
| `/cores/scummvm/gob.svm` | gob | `445D2E28` |
| `/cores/scummvm/kyra.svm` | kyra | `60A27744` |
| `/cores/scummvm/lure.svm` | lure | `9120A613` |
| `/cores/scummvm/neverhood.svm` | neverhood | `C41FB79B` |
| `/cores/scummvm/queen.svm` | queen | `BEC4686B` |
| `/cores/scummvm/saga.svm` | saga | `F57886B2` |
| `/cores/scummvm/sci.svm` | sci | `31C3041F` |
| `/cores/scummvm/scumm.svm` | scumm | `19E0DE8F` |
| `/cores/scummvm/sky.svm` | sky | `E1723CCE` |
| `/cores/scummvm/sword1.svm` | sword1 | `767A2D02` |
| `/cores/scummvm/sword2.svm` | sword2 | `261B4F1E` |
| `/cores/scummvm/teenagent.svm` | teenagent | `2D89BA5D` |
| `/cores/scummvm/touche.svm` | touche | `471F9154` |
| `/cores/scummvm/drascula.dat` | ScummVM data | `-` |
| `/cores/scummvm/kyra.dat` | ScummVM data | `-` |
| `/cores/scummvm/lure.dat` | ScummVM data | `-` |
| `/cores/scummvm/neverhood.dat` | ScummVM data | `-` |
| `/cores/scummvm/teenagent.dat` | ScummVM data | `-` |

El menú de PAUSE dentro de un juego los muestra en la línea *ScummVM*, por ejemplo
`scumm D4B4D1CA L3`: motor, identificador del fichero de motor y versión del cargador. El
identificador solo cambia cuando cambia el fichero, así que una actualización sustituye solo
los ficheros con identificador nuevo. Cada versión publica los suyos en sus notas.

## Compatibilidad

✅ probado en la consola · 🟡 debería funcionar, aún sin probar en la consola · ❌ no soportado

| Juego | Motor | Estado | Notas |
|---|---|:-:|---|
| Maniac Mansion (PC) | SCUMM | ✅ | |
| Maniac Mansion (NES) | SCUMM | ✅ | |
| Zak McKracken and the Alien Mindbenders | SCUMM | ✅ | |
| Indiana Jones y la Última Cruzada | SCUMM | ✅ | |
| Loom | SCUMM | ✅ | |
| The Secret of Monkey Island (EGA, VGA, hablada) | SCUMM | ✅ | |
| Monkey Island 2: LeChuck's Revenge | SCUMM | ✅ | |
| Yonkey Island ([charnego.krusher.net](https://charnego.krusher.net)) | SCUMM | ✅ | parodia de fans de Monkey Island (CD) en castellano «charnego»; añade `game=monkey` a su `.scummvm` |
| Indiana Jones and the Fate of Atlantis | SCUMM | ✅ | |
| Day of the Tentacle | SCUMM | ✅ | |
| Sam & Max Hit the Road | SCUMM | ✅ | |
| Full Throttle | SCUMM | ✅ | el primer arranque prepara el juego (unos minutos) |
| Beneath a Steel Sky | Sky | ✅ | el primer arranque prepara el juego (unos minutos) |
| Sołtys | CGE | ✅ | |
| Lure of the Temptress | Lure | ✅ | |
| Broken Sword: La leyenda de los templarios | Sword1 | ✅ | vídeos una vez convertidos; mira las notas |
| Broken Sword II: Las fuerzas del mal | Sword2 | ✅ | vídeos una vez convertidos; mira las notas |
| Gobliiins | Gob | ✅ | no guarda partidas: el juego usa códigos de nivel |
| Ween: The Prophecy | Gob | ✅ | se guarda desde su propio menú, no desde el de Retro-Go |
| Cruise for a Corpse | Cruise | ✅ | su menú guarda una partida; más, con los save states de Retro-Go |
| Operation Stealth | Cine | ✅ | su menú guarda una partida; más, con los save states de Retro-Go |
| Flight of the Amazon Queen | Queen | ✅ | |
| Drascula: The Vampire Strikes Back | Drascula | ✅ | el primer arranque descomprime el juego (unos minutos) |
| DreamWeb | DreamWeb | ✅ | sus terminales piden escribir: GAME abre el teclado |
| Teenagent | Teenagent | ✅ | se guarda con los save states de Retro-Go |
| Inherit the Earth: Quest for the Orb | SAGA | ✅ | también la traducción de fans al español |
| Simon the Sorcerer | AGOS | ✅ | |
| Simon the Sorcerer II | AGOS | ✅ | |
| The Legend of Kyrandia | Kyra | ✅ | |
| King's Quest V | SCI | ✅ | el primer arranque prepara el juego (unos minutos); ver las notas |
| King's Quest VI (CD) | SCI | ✅ | igual; también la traducción de fans al español |
| Space Quest IV (CD) | SCI | ✅ | igual; también la traducción de fans al español |
| Leisure Suit Larry 5 | SCI | ✅ | igual |
| Freddy Pharkas: Frontier Pharmacist (CD) | SCI | ✅ | igual |
| Touché: The Adventures of the Fifth Musketeer (CD) | Touché | ✅ | a media resolución; su música de CD en MP3; ver las notas |
| The Neverhood | Neverhood | ✅ | a media resolución; sus vídeos se convierten una vez en un PC; ver las notas |
| The Dig | SCUMM | ❌ | no cabe en la flash |
| The Curse of Monkey Island | SCUMM | ❌ | no cabe en la memoria |
| Versiones de Macintosh | — | ❌ | |
| Versiones de FM-Towns | — | ❌ | |

Abre una sección:

<details>
<summary><b>Instalación</b></summary>

1. Descomprime la versión en la raíz de la SD. Lleva el cargador, `/cores/scummvm.bin`, y
   un fichero por motor de juegos en `/cores/scummvm/` (`scumm.svm`, `sky.svm`, `cge.svm`,
   `lure.svm`, `sword1.svm`, `gob.svm`…), con `engines.txt`, la tabla que dice qué motor lleva
   cada juego: el cargador mira los ficheros del juego y arranca el motor que le toca. Todos tienen que ser de la misma versión. Al actualizar no hace falta borrar
   nada: los ficheros nuevos sustituyen a los viejos.
2. Copia los ficheros de cada juego, tal cual (`000.lfl`, `901.lfl`, `disk01.lec`…), en una
   carpeta propia dentro de `/scummvm/` — fuera de `/roms`, para que no salga en el menú.
3. Pon en `/roms/scummvm/` un fichero de texto `.scummvm` por juego. Su nombre es lo que
   muestra el menú; dentro, escribe el nombre de la carpeta del juego:

   ```
   /roms/scummvm/The Secret of Monkey Island.scummvm    (contiene: monkey)
   /scummvm/monkey/000.lfl
   /scummvm/monkey/901.lfl
   ...
   ```

   Si el fichero está vacío se usa la carpeta `/scummvm/<nombre del fichero>`. También vale
   una ruta completa (`/juegos/monkey`). Comprueba que el fichero no termine en `.txt`
   (activa ver las extensiones en Windows).
4. La primera vez que se abre un juego sus ficheros se copian a la flash externa (barras de
   progreso); después arranca directamente. Los ficheros de más de 24 MB (las voces de las
   versiones habladas) se leen de la SD.

   Los juegos que una versión anterior de este core ya copió a la flash se copian una vez
   más (sus ficheros de datos ahora se guardan descifrados, ver "Cómo está hecho").

   Un juego que está en la flash sale marcado en la lista de juegos de Retro-Go, como en
   los demás sistemas (firmware 2.0.0-rc1 o posterior; con uno anterior los juegos van
   igual y no se ve ninguna marca). La marca es el fichero `.scummvm` del juego, que el core copia
   también a la flash (la lista solo busca el fichero que muestra). Se pone al arrancar el
   juego: uno copiado antes de esta versión recibe su marca la primera vez que se abre.
   Editar el fichero `.scummvm` puede quitar la marca hasta que el juego se vuelva a abrir
   (la lista lo busca por nombre, fecha y tamaño del fichero; un cambio que no cambia el
   tamaño, de `language=es` a `language=en`, puede conservarla). La marca ocupa un bloque
   de borrado de la flash: 4 KB en la mayoría de los chips. En los
   chips con bloques de 256 KB (Spansion) no se escribe, así que ahí los juegos no salen
   marcados. Es una pista, no una garantía: tras una copia cancelada con B, o cuando
   otros juegos han echado de la flash parte de este, un juego marcado puede arrancar con
   una copia.
5. **Pistas de audio de CD** (`track1.mp3`, `track2.flac`…: la música, y en algunos juegos
   las voces): funcionan FLAC, MP3 y Ogg Vorbis. **Lo mejor es FLAC con tabla de búsqueda.**
   Para empezar una pista por la mitad, un MP3 hay que leerlo desde el principio hasta ese
   punto, y en una pista larga el juego se para varios segundos (Loom CD: antes de cada
   frase). Un FLAC con tabla de búsqueda salta directo. Ocupa varias veces más, lo que a la
   SD le da igual. Desde un MP3, con ffmpeg y la herramienta `flac` (ffmpeg solo no escribe
   la tabla de búsqueda): `ffmpeg -i track1.mp3 track1.wav` y luego
   `flac --best -S 1s track1.wav`. Suena igual que el MP3.

</details>

<details>
<summary><b>Notas de cada juego</b></summary>

"La carpeta del juego" es, aquí abajo, la carpeta que has creado para ese juego dentro de
`/scummvm/` en la tarjeta SD (mira *Instalación*, paso 2), por ejemplo `/scummvm/neverhood/`.

**Full Throttle**

Copia el juego entero tal cual (`FT.LA0`, `FT.LA1`, `MONSTER.SOU` y las carpetas `DATA` y
`VIDEO`) en su carpeta. `FT.LA1` (152 MB) no cabe en la flash: la primera vez, el core copia
lo que contiene salvo los sonidos en `FT.LA1.gwpack`, a su lado (28 MB, deja ese espacio
libre en la SD), y eso lo pone en la flash; lo muestra una barra de progreso y tarda unos
minutos (si la barra parece parada, sigue trabajando). Los sonidos, las voces y los vídeos
se leen de la SD según se reproducen. Si los
ficheros del juego cambian, el paquete se vuelve a hacer; se puede borrar cuando se quiera.

The Dig no cabe: solo los gráficos de sus personajes ocupan 57 MB. Al abrirlo (y The Curse of
Monkey Island) el core avisa de que no está en esta versión en vez de arrancarlo.

**Beneath a Steel Sky**

Copia `sky.dsk`, `sky.dnr` y `sky.cpt` en la carpeta del juego (`sky.cpt` viene con ScummVM,
no con el juego). La primera vez, el core descomprime todo menos las voces en
`sky.dsk.gwpack`, a su lado (38 MB, deja ese espacio libre en la SD), y lo pone en la flash;
lo muestra una barra de progreso y tarda unos minutos. Las voces se leen de la SD. TIME abre
el panel de control del propio juego (guardar, cargar, volumen, velocidad del texto).

**Sołtys**

Copia `vol.cat` y `vol.dat` en la carpeta del juego (es freeware: scummvm.org/games).
`vol.dat` se guarda descifrado en la flash y los sprites se dibujan desde ahí.

**Lure of the Temptress**

Copia `DISK1.VGA` a `DISK4.VGA` en la carpeta del juego. El `lure.dat` de ScummVM (viene con
ScummVM, no con el juego) va en el zip de la versión, en `/cores/scummvm`, y se copia a la
carpeta del juego en el primer arranque. Todo va a la flash.

**Broken Sword: La leyenda de los templarios** (PC CD)

Instalarlo, paso a paso:

1. Copia las carpetas `clusters`, `music`, `speech` y `smackshi` del CD en la carpeta del
   juego. ScummVM reconoce el juego por `smackshi/intro.smk`.
2. En su fichero `.scummvm`, añade una línea `language=` con tu idioma (`language=es`,
   `language=fr`…), o los subtítulos salen en inglés.
3. *Opcional, para los vídeos.* Un vídeo Smacker no se puede reproducir en la consola
   (necesita más de 1,5 MB para descodificarlo), así que se convierten en un PC, una vez.
   Sin esto, los vídeos simplemente se saltan.
   - Instala Python 3, **numpy** (`python -m pip install numpy`) y **ffmpeg** (Windows:
     `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
     ffmpeg`). Después abre una ventana de terminal nueva, o todavía no los encuentra.
   - En la carpeta de los `.smk`, ejecuta `python3 smk2gwv.py VIDEO.SMK` (el script es
     `tools/smk2gwv.py` de este repositorio; en Windows `python smk2gwv.py VIDEO.SMK`). Crea
     `VIDEO.gwv`, el mismo vídeo al tamaño de la pantalla con su sonido. Para convertirlos
     todos de una vez en PowerShell: `Get-ChildItem *.smk | ForEach-Object { python smk2gwv.py $_.Name }`.
   - Copia los `.gwv` en `smackshi` de la tarjeta, junto a los `.smk`. Los diecinueve ocupan
     unos 72 MB.

Conviene saber:

- El juego ocupa 150 MB y no cabe entero en la flash: en ella van la parte común y las
  **zonas** (París 1, París 2, Irlanda, Siria…) por las que has pasado últimamente, tantas
  como quepan. El primer arranque copia unos 28 MB: tarda un rato.
- Al viajar a una zona que no está en la flash, el juego **se guarda solo y vuelve al menú**
  con un aviso (en el idioma del menú de Retro-Go). Vuelve a entrar: se copia esa zona (con
  barra de progreso) y sigues justo donde estabas. Ese arranque siempre sigue desde ahí,
  elijas continuar o partida nueva; después, los menús funcionan como siempre.
- La barra de progreso solo sale cuando hay que copiar algo: cargar una partida de una zona
  que ya está en la flash arranca enseguida. Cargar una de una zona que se quitó para hacer
  sitio a otra la vuelve a copiar, una vez.
- Para empezar de nuevo: *Partida nueva* en Retro-Go abre el panel del juego cuando hay
  partidas guardadas — *Start* empieza desde el principio, *Restore* carga una partida,
  *Quit* vuelve al menú. *Restart* en el panel del juego hace lo mismo.
- El juego se dibuja a la mitad de tamaño, como lo muestra la pantalla, así que no se pierde nada.

**Broken Sword II: Las fuerzas del mal** (PC CD)

Instalarlo, paso a paso:

1. El juego viene en dos CD. Copia las carpetas `clusters` de **los dos** en una sola carpeta
   `clusters` dentro de la carpeta del juego (los archivos que comparten son iguales;
   `music1.clu`/`speech1.clu` vienen del primer CD y `music2.clu`/`speech2.clu` del segundo),
   y la carpeta `sword2` de cualquiera de ellos. ScummVM reconoce el juego por
   `clusters/resource.tab`.
2. *Opcional, para los vídeos.* Como en el primer juego, los vídeos Smacker se convierten en
   un PC, una vez (mira el paso 3 de Broken Sword, más arriba, para lo que hay que instalar
   y cómo ejecutar `smk2gwv.py`). Los vídeos están en las carpetas `smacks` de los dos CD:
   pon los `.gwv` en una carpeta `smacks` dentro de la carpeta del juego. Los diecisiete
   ocupan unos 106 MB. Sin ellos, los vídeos simplemente se saltan.

Conviene saber:

- Funciona como el primer juego: en la flash van la parte común y la **zona** en la que
  estás (París, Marsella, Quaramonte, el Caribe, la jungla, la pirámide…), y al viajar a
  otra el juego **se guarda solo y vuelve al menú** con un aviso; vuelve a entrar y se
  copia esa zona, una vez, y sigues donde estabas.
- Las barras del arranque dicen qué se está copiando y que solo pasa una vez
  (`1/3: París (solo 1 vez)`). El primer arranque copia unos 43 MB; la zona más grande, el
  interior de la pirámide, 53 MB con la parte común.
- **B** es el botón izquierdo del ratón (andar, usar, hablar) y **A** el derecho (mirar).
- Los nombres de las cosas bajo el puntero salen desde el principio. Las opciones del panel
  del juego no se conservan de un arranque al siguiente.
- Al guardar desde el panel del juego con el nombre vacío, se guarda con la fecha y la
  hora; GAME abre el teclado en pantalla para escribir uno.
- El juego se dibuja a la mitad de tamaño, como lo muestra la pantalla, y sus textos como
  en el primer juego.

**Loom** (CD con voces)

Copia los archivos del CD con su pista de audio como `track1.flac` (o `track1.mp3`) en la
misma carpeta: las voces y la música son esa única pista.

Usa `track1.flac` con tabla de búsqueda, no el MP3: cada frase es un salto dentro de esa
pista de casi una hora, y con un MP3 el juego se para varios segundos antes de cada una (ver
"Instalación", pistas de audio de CD).

**Gobliiins y Ween: The Prophecy**

Estos dos no tienen save states de Retro-Go. Gobliiins se guarda con sus códigos de nivel;
Ween se guarda y se carga desde su propio menú, donde están también los jokers.

**Cruise for a Corpse**

Los dos botones a la vez abren el menú del juego. *Save* guarda ahí **una sola** partida,
sin preguntar nada, y *Load* la recupera; para tener varias, usa los save states de
Retro-Go. El juego pide su protección anticopia (la rueda), que ScummVM no se salta.

**Operation Stealth**

Igual que Cruise for a Corpse: los dos botones a la vez abren el menú del juego, donde
*Save game* guarda **una sola** partida y *Restore game* la recupera. *Backup Drive* no hace
nada aquí.

**Flight of the Amazon Queen**

Copia `queen.1c` (la versión CD, gratuita: scummvm.org/games) o `queen.1` en la carpeta del
juego. TIME abre el diario del juego: toca una línea y luego *Guardar* (se llama "Save N",
porque no hay teclado) o *Recuperar*.

**Drascula: The Vampire Strikes Back**

Copia los ficheros del juego (`Packet.001`, los demás `packet` y las pistas de música del CD)
en su carpeta; el juego es gratuito (scummvm.org/games). El `drascula.dat` de ScummVM va en el
zip de la versión y se copia a la carpeta del juego en el primer arranque. El primer arranque
también descomprime los `packet` en una carpeta `gwx` junto a ellos (63 MB, así que deja ese
espacio libre en la tarjeta); lo indica una barra de progreso y tarda varios minutos. Si la
carpeta tiene varios idiomas (la edición internacional), arranca en el idioma de la consola;
`language=en` (o `fr`, `de`, `it`) en el fichero `.scummvm` elige otro. TIME abre la pantalla
de guardar del juego: toca una línea (una vacía se llama "Partida N") y luego *Save* o *Load*.

**DreamWeb**

Copia los ficheros del juego tal cual (`DREAMW*.*`, la carpeta de voces y la pista de música)
en su carpeta. El iconito de arriba a la derecha abre las opciones del juego: el del
disquete guarda y carga (una línea vacía se llama "PARTIDA N"). Los ordenadores del juego
piden escribir órdenes (`LIST`, `READ`…): GAME abre el teclado en pantalla.

**Teenagent**

Copia los ficheros `.RES` del juego en su carpeta (el juego es gratuito: scummvm.org/games).
El `teenagent.dat` de ScummVM va en el zip de la versión y se copia a la carpeta del juego en
el primer arranque. El juego no tiene menú de guardar propio: guarda con los save states de
Retro-Go (no mientras hay una escena o una conversación).

**Inherit the Earth: Quest for the Orb**

Copia los ficheros `.RSC` del juego (y `P2_A.iaf` / `P2_A.voc` si lo hay) en su carpeta. TIME
abre las opciones del juego: una partida nueva se llama con la fecha y la hora, que se puede dejar
o cambiar con el teclado de GAME. Las animaciones, voces y sprites se leen de la tarjeta según se
usan (el juego pide más memoria de la que tiene la consola). Con la traducción de fans al español,
el core muestra bien sus tildes y pone también en español los textos propios de ScummVM (subtítulos
de la intro, verbos, opciones, puzle); las demás versiones no cambian.

**Touché: The Adventures of the Fifth Musketeer**: el juego es de 640x400 y se guarda a media
resolución, 320x200, la de la pantalla: no se pierde nada de lo que se ve, con la cuarta parte
de memoria. Los diálogos y el menú se dibujan con letras una vez y media más grandes, para que
se lean a ese tamaño.

- **Su música de CD tiene que estar en MP3**, `track02.mp3`…: el descodificador de Ogg Vorbis
  necesita 95 KB que las salas más grandes no dejan. Convierte las pistas `.ogg` con, por
  ejemplo, `ffmpeg -i track02.ogg track02.mp3`. Sin las pistas, el juego toca su propia música
  MIDI.
- Copia los ficheros del CD tal cual: `TOUCHE.DAT` puede estar en la carpeta del juego o, como
  en el CD, en su carpeta `DATABASE`; los ficheros `OBJ` y `V…` van en la carpeta del juego.

**The Neverhood** (CD de Windows)

El juego es de 640x480 y se juega a media resolución, 320x240, la de la pantalla. Casi todo
son vídeos (cada paso de un sitio a otro es uno), y la consola no puede descodificarlos tal
como vienen, así que se convierten **una vez, en un PC**. Paso a paso:

1. **En tu PC**, pon los ficheros `.BLB` del CD en una carpeta: `A.BLB`, `C.BLB`, `HD.BLB`,
   `I.BLB`, `M.BLB`, `S.BLB` y `T.BLB`. El resto del CD no hace falta.
2. Instala Python 3, **numpy** (`python -m pip install numpy`) y **ffmpeg** (Windows:
   `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
   ffmpeg`). Después abre una ventana de terminal nueva, o todavía no los encuentra.
3. Convierte los vídeos con `tools/nhfilms.py` de este repositorio, pasándole esa carpeta:
   `python3 nhfilms.py "/ruta/a/esa/carpeta"` (en Windows `python nhfilms.py "C:\...\carpeta"`).
   Tarda unos minutos y escribe **`neverhood.gwf`** (unos 600 MB) en la misma carpeta.
4. **En la tarjeta SD**, crea la carpeta del juego (por ejemplo `/scummvm/neverhood/`) y
   copia en ella los siete `.BLB` y `neverhood.gwf`.
5. Crea `/roms/scummvm/The Neverhood.scummvm`, un fichero de texto que solo contenga
   `neverhood` (el nombre de la carpeta), como con cualquier otro juego.
6. Arráncalo. El primer arranque descomprime los gráficos y sonidos del juego en
   **`neverhood.gwp`** (unos 130 MB, así que deja ese espacio libre) en la carpeta del juego,
   con una barra de progreso. Tarda un rato, y solo pasa una vez. El `neverhood.dat` de
   ScummVM (en el zip de la versión, en `/cores/scummvm/`) se copia solo a la carpeta del juego.

Sin `neverhood.gwf`, el juego se para en el primer vídeo y lo dice.

Conviene saber:

- Se puede guardar desde el menú del propio juego y con los save states de Retro-Go. No hay
  teclado para poner nombre a una partida nueva: pulsa *Save* sin tocar ninguna línea y se
  llama "Save 1", "Save 2"…; toca antes una línea para guardar encima de ella.
- Al abrir el menú del juego la sala se libera y se vuelve a montar al salir: Klaymen aparece
  entonces en la entrada de la sala, como al cargar una partida.
- No borres `neverhood.gwp` (si lo borras se vuelve a crear, y tarda un rato).
- Los textos de las paredes (el Hall of Records) se leen con dificultad a media resolución.

**Juegos de Sierra (SCI)**: King's Quest V y VI, Space Quest IV, Leisure Suit Larry 5, Freddy
Pharkas…

- Copia los ficheros del juego tal cual (`RESOURCE.MAP`, `RESOURCE.000`…, y en las versiones CD
  `RESOURCE.AUD` / `RESOURCE.SFX`). Para una traducción de fans, copia sus ficheros en la misma
  carpeta, sustituyendo los del juego.
- **Solo los ficheros de esa versión.** Ficheros de parche que sobren de otra versión o
  traducción (`.v56`, `.p56`, `.scr`, `.msg`…) se cargan por encima de los del juego y lo
  rompen: pantalla de colores y "Access violation" al entrar en alguna sala.
- El primer arranque muestra "Preparando juego (solo 1 vez)": escribe `sci.gwpack` en la
  carpeta del juego (alrededor de un minuto en King's Quest V) y luego lo copia a la flash. **No borres `sci.gwpack`**: la copia de la
  flash se comprueba contra él cada vez (y se rehace si algo la ha pisado). Si lo borras se
  vuelve a crear, pero tarda un rato.
- Los ficheros del juego se leen de la tarjeta; las voces y la música de las versiones CD se
  leen según suenan.
- King's Quest VI se juega en su modo de baja resolución.
- Se puede guardar desde el menú del propio juego y con los save states de Retro-Go.

</details>

<details>
<summary><b>Decirle a ScummVM qué juego es</b></summary>

ScummVM reconoce cada juego por una huella de sus ficheros y conoce miles de versiones. Con
una copia poco común (una edición rara, una versión hablada de aficionados…) tiene que
adivinar, y puede equivocarse. Se lo puedes indicar con líneas opcionales en el `.scummvm`,
debajo del nombre de la carpeta:

```
monkey_talkie
game=monkey
platform=pc
language=es
```

| Línea | Significado |
|---|---|
| `game=` | qué juego es, con el nombre corto de ScummVM (tabla abajo). Casi siempre basta con esta. |
| `platform=` | el ordenador para el que se hizo la versión: `pc`, `amiga`, `atari`, `fmtowns`, `segacd`… |
| `language=` | `es`, `en`, `fr`, `de`, `it`… |
| `extrapath=` | una subcarpeta (de la carpeta del juego, o una ruta absoluta) con más ficheros del juego, como las pistas de música de CD: `extrapath=cd_music_flac` para el Monkey Island Ultimate Talkie. |

Con `game=` solo se tiene en cuenta ese juego, igual que al añadirlo a mano en el lanzador de
ScummVM; `platform=` y `language=` descartan las versiones que no coinciden. Sin estas
líneas no cambia nada: ScummVM elige lo que encuentra en la carpeta.

| Juego | `game=` |
|---|---|
| Maniac Mansion | `maniac` |
| Zak McKracken and the Alien Mindbenders | `zak` |
| Indiana Jones y la Última Cruzada | `indy3` |
| Loom | `loom` |
| The Secret of Monkey Island | `monkey` |
| Monkey Island 2: LeChuck's Revenge | `monkey2` |
| Indiana Jones and the Fate of Atlantis | `atlantis` |
| Day of the Tentacle | `tentacle` |
| Sam & Max Hit the Road | `samnmax` |
| Full Throttle | `ft` |
| Beneath a Steel Sky | `sky` |
| Sołtys | `soltys` |
| Lure of the Temptress | `lure` |
| Broken Sword | `sword1` |
| Broken Sword II | `sword2` |

El nombre corto de cada juego está en la
[lista de compatibilidad](https://www.scummvm.org/compatibility/) de ScummVM, columna
"ScummVM ID", sin el motor delante (`scumm:ft` → `game=ft`). La lista incluye todos los
motores, no solo los de LucasArts, pero por ahora este core ejecuta los juegos de la
tabla: SCUMM (The Dig y The Curse of Monkey Island no), Beneath a Steel Sky, Sołtys, Lure of the Temptress y Broken Sword (I y II).

No arreglan una copia incompleta ni las versiones que este core deja fuera a propósito:
Macintosh (sus buffers están recortados para ahorrar memoria) y FM-Towns.

</details>

<details>
<summary><b>Partidas guardadas</b></summary>

- **Menú de Retro-Go (PAUSE/SET):** *Save & Continue*, *Save & Quit* y *Reload*, con los 4
  huecos del firmware y su vista previa, como en los demás cores. Al apagar también se
  guarda, y *Resume* en la lista de juegos sigue desde ahí. Estas partidas van donde el
  firmware guarda las de todos los cores.
  - Las vistas previas se ven en la lista de juegos de Retro-Go. En la lista de *Reload*
    dentro de un juego, los huecos muestran su fecha y hora sobre el juego tal como está, y
    pasar de uno a otro es inmediato.
  - Para ver ahí también la vista previa de cada hueco: PAUSE/SET → Opciones → **Vistas
    previas** → *Sí*. Tarda alrededor de un segundo por hueco, con la pantalla parada
    mientras tanto, y la imagen sale con los colores de la sala en la que estás. La elección
    se guarda para todos los juegos.
- **Menú propio del juego (TIME):** lo que abre F5 en un PC: salvar, cargar, jugar, salir.
  El nombre se escribe con el teclado en pantalla (GAME); si se deja vacío, se usa la fecha y
  la hora. Estas partidas son los ficheros normales de ScummVM, en `/saves/scummvm/`.
- Las partidas no llevan miniatura (costaría 128 KB de memoria).

</details>

<details>
<summary><b>Controles</b></summary>

| Botón | Acción |
|---|---|
| Cruceta | mover el puntero (acelera al mantener); empieza en el centro de la pantalla |
| B | clic izquierdo |
| A | clic derecho |
| GAME | teclado en pantalla |
| TIME | F5: menú propio del juego (salvar, cargar, salir) |
| START (Zelda) | Esc: saltar escena |
| SELECT (Zelda) | `.`: saltar la frase actual (The Neverhood: Espacio, salta un vídeo o parte de una escena) |
| PAUSE/SET | menú de Retro-Go (guardar, cargar, opciones) |

**Teclado en pantalla** (GAME): dos filas encima de la imagen y dos debajo, así nunca tapa
el juego. La cruceta mueve, A escribe, B o GAME lo cierran; `Shf` pone la siguiente letra en
mayúscula (dos veces: bloqueada). Tiene Esc, Enter, Espacio, Retroceso, F1–F10, números y
letras; en una Mario, Esc (saltar escena), `.` (saltar frase) y Enter ("pulsa ENTER para
continuar") se escriben desde aquí.

**Subtítulos**: en las versiones habladas están activados. Para cambiarlo: PAUSE/SET →
Opciones → Subtítulos (voz y texto / solo texto / solo voz), o `Txt` en el teclado (Ctrl+T).
La elección se guarda para todos los juegos.

</details>

<details>
<summary><b>Cuando un juego no arranca</b></summary>

Si un juego vuelve al menú de Retro-Go, el motivo sale en pantalla y queda escrito en
`/saves/scummvm/scummvm.log`.

- *Carpeta del juego vacía o no encontrada*: la carpeta que dice el fichero `.scummvm` no
  está en `/scummvm/`, o no tiene nada dentro.
- *Ningún juego conocido en esta carpeta*: ninguno de sus ficheros es de los que el core
  usa para reconocer un juego.
- *El motor de este juego no está en esta versión del core*: el juego se reconoce, pero no
  hay fichero de motor para él en `/cores/scummvm/` (el aviso dice cuál).
- *Esta versión del juego no está soportada*: el motor está, pero no conoce esa edición del
  juego.
- *Faltan ficheros del core o son de otra versión*: `/cores/scummvm.bin` y los ficheros de
  `/cores/scummvm/` no son de la misma versión. Cópialos todos otra vez.
- El cargador elige el motor por los ficheros del juego, con la tabla
  `/cores/scummvm/engines.txt`. Para elegirlo a mano, añade una línea `engine=sky` (o
  `scumm`, `cge`, `lure`, `sword1`, `gob`) al fichero `.scummvm` del juego.
- Qué ficheros hay en la tarjeta: el menú de PAUSE dentro de un juego tiene una línea
  *ScummVM* como `scumm D4B4D1CA L3` — el motor, el identificador de ese fichero de motor y
  la versión del cargador. Las primeras líneas del log dicen lo mismo. Cada versión publica
  sus identificadores.

</details>

<details>
<summary><b>Cómo está hecho</b></summary>

- `scummvm.bin` es un cargador de 5 KB (`src/stub.c`). ScummVM va en una imagen por motor,
  `/cores/scummvm/<motor>.svm`: un ScummVM entero con ese motor solo, así un juego no lleva
  el código de los demás en la flash ni sus tablas en la memoria, y un cambio en un motor
  cambia un solo fichero. El cargador elige la imagen por los ficheros del juego, la copia a
  la flash y la arranca.
- En cada imagen, lo esencial (acceso a la SD, el heap) va en la RAM; el resto de ScummVM
  (de 1,6 a 3 MB de código) se ejecuta directamente desde la flash externa (XIP), reubicado
  a la dirección donde quedó (`tools/xip_pack.py`, `src/stub.c`).
- Los ficheros del juego se leen desde la flash externa, sin copiarlos a RAM. Los de datos
  de los juegos SCUMM v4-v6 (cifrados con XOR 0x69 en el disco) se guardan descifrados, así
  el motor usa las habitaciones, disfraces y scripts donde están en vez de cargarlos en el
  heap — lo que permite que quepan Sam & Max y los demás juegos VGA grandes.
- Las voces y la música de CD comprimidas se decodifican con decodificadores pequeños de un
  solo fichero en vez de las librerías que usa ScummVM (`src/gw_codecs.h`): Ogg Vorbis con
  stb_vorbis (`.sog`, `trackN.ogg`), MP3 con minimp3 (`.so3`, `trackN.mp3`) y FLAC con
  dr_flac (`.sof`, `trackN.flac`). Las voces sin comprimir (`.sou`) funcionan como en ScummVM.
- El heap usa toda la RAM libre que deja el firmware (~900 KB en varias zonas, `src/heap.c`);
  los buffers de pantalla del motor SCUMM tienen una zona propia para que los cambios de
  habitación no la fragmenten.
- `patches/` contiene cambios a ScummVM que se aplican al compilar (`GW_SCUMM_SLIM`): buffers
  más pequeños, sin diálogos de la GUI (van al registro), partidas sin miniatura y escritas al
  momento para el menú de Retro-Go, recursos liberados cuando falta memoria y las huellas de
  algunas copias españolas que ScummVM no conocía.

</details>

<details>
<summary><b>Compilar</b></summary>

```
git submodule update --init
make              # out/scummvm.bin (el cargador) y out/scummvm/<motor>.svm
                  # (arm-none-eabi-gcc en el PATH o GCC_PATH=...)
make dist         # out/scummvm-retro-go-sd.zip (se descomprime en la raíz de la SD) y out/versions.md
make mono         # out/mono/scummvm.bin: todos los motores en un solo .bin, como antes de la 0.1.0
make host         # versión de PC para pruebas: build/host/scummvm_host <carpeta del juego>
make host-gwheap  # lo mismo con el heap de la consola, para encontrar faltas de memoria
```

Las versiones se compilan con el Arm GNU Toolchain 15.2.Rel1 (`arm-gnu-toolchain-15.2.rel1`, el que
baja la CI): la compilación es reproducible, así que con él salen los mismos archivos byte a byte, con
los mismos ids de motor.

`tools/host/` tiene las herramientas de medición de memoria en el PC
([tools/host/README.md](tools/host/README.md)).

</details>

## Licencia

Este proyecto es software libre con la **Licencia Pública General de GNU, versión 3 o (a tu
elección) cualquier versión posterior** ([COPYING](COPYING)), la misma de ScummVM, en el que se
basa. No tiene ninguna garantía.

Algunas partes tienen su propia licencia:

| Parte | Licencia |
|---|---|
| `contrib/sd_onecmd/` | MIT ([LICENSE](contrib/sd_onecmd/LICENSE)) |
| `sdk/`: el código que une un núcleo con el firmware, de Sylverb y los colaboradores de Retro-Go SD | MIT ([sdk/LICENSE](sdk/LICENSE)), desde [este cambio](https://github.com/sylverb/game-and-watch-retro-go-sd/commit/a6abb9e05ae850144e967cc9183a568840664cc1) |
| `sdk/include/Core/`: otras 23 cabeceras del [firmware Retro-Go SD](https://github.com/sylverb/game-and-watch-retro-go-sd) | GPLv2, la del firmware |
| `sdk/include/`: HAL de STM32, CMSIS, FatFs y el resto | la suya ([sdk/LICENSE](sdk/LICENSE)) |
| `src/third_party/` | minimp3: CC0; dr_flac y stb_vorbis: dominio público o MIT; TLSF: BSD |

Los juegos no están incluidos y son de sus dueños.
