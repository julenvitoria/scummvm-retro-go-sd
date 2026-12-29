# Notas de cada juego

[← ScummVM para Game & Watch](../README.es.md) · [English](game-notes.md) | **Español**

**Índice:** [Full Throttle](#full-throttle) ·
[Beneath a Steel Sky](#beneath-a-steel-sky) ·
[Sołtys](#sołtys) ·
[Lure of the Temptress](#lure-of-the-temptress) ·
[Broken Sword: La leyenda de los templarios (PC CD)](#broken-sword-la-leyenda-de-los-templarios-pc-cd) ·
[Broken Sword II: Las fuerzas del mal (PC CD)](#broken-sword-ii-las-fuerzas-del-mal-pc-cd) ·
[Loom (CD con voces)](#loom-cd-con-voces) ·
[Gobliiins y Ween: The Prophecy](#gobliiins-y-ween-the-prophecy) ·
[Cruise for a Corpse](#cruise-for-a-corpse) ·
[Operation Stealth](#operation-stealth) ·
[Flight of the Amazon Queen](#flight-of-the-amazon-queen) ·
[Drascula: The Vampire Strikes Back](#drascula-the-vampire-strikes-back) ·
[DreamWeb](#dreamweb) ·
[Teenagent](#teenagent) ·
[Inherit the Earth: Quest for the Orb](#inherit-the-earth-quest-for-the-orb) ·
[Touché: The Adventures of the Fifth Musketeer](#touché-the-adventures-of-the-fifth-musketeer) ·
[The Neverhood (CD de Windows)](#the-neverhood-cd-de-windows) ·
[Juegos de Sierra (SCI)](#juegos-de-sierra-sci)

"La carpeta del juego" es, aquí abajo, la carpeta que has creado para ese juego dentro de
`/scummvm/` en la tarjeta SD (mira [Instalación](installation.es.md), paso 2), por ejemplo `/scummvm/neverhood/`.

## Full Throttle

Copia el juego entero tal cual (`FT.LA0`, `FT.LA1`, `MONSTER.SOU` y las carpetas `DATA` y
`VIDEO`) en su carpeta. `FT.LA1` (152 MB) no cabe en la flash: la primera vez, el core copia
lo que contiene salvo los sonidos en `FT.LA1.gwpack`, a su lado (28 MB, deja ese espacio
libre en la SD), y eso lo pone en la flash; lo muestra una barra de progreso y tarda unos
minutos (si la barra parece parada, sigue trabajando). Los sonidos, las voces y los vídeos
se leen de la SD según se reproducen. Si los
ficheros del juego cambian, el paquete se vuelve a hacer; se puede borrar cuando se quiera.

The Dig no cabe: solo los gráficos de sus personajes ocupan 57 MB. Al abrirlo (y The Curse of
Monkey Island) el core avisa de que no está en esta versión en vez de arrancarlo.

## Beneath a Steel Sky

Copia `sky.dsk`, `sky.dnr` y `sky.cpt` en la carpeta del juego (`sky.cpt` viene con ScummVM,
no con el juego). La primera vez, el core descomprime todo menos las voces en
`sky.dsk.gwpack`, a su lado (38 MB, deja ese espacio libre en la SD), y lo pone en la flash;
lo muestra una barra de progreso y tarda unos minutos. Las voces se leen de la SD. TIME abre
el panel de control del propio juego (guardar, cargar, volumen, velocidad del texto).

## Sołtys

Copia `vol.cat` y `vol.dat` en la carpeta del juego (es freeware: scummvm.org/games).
`vol.dat` se guarda descifrado en la flash y los sprites se dibujan desde ahí.

## Lure of the Temptress

Copia `DISK1.VGA` a `DISK4.VGA` en la carpeta del juego. El `lure.dat` de ScummVM (viene con
ScummVM, no con el juego) va en el zip de la versión, en `/cores/scummvm`, y se copia a la
carpeta del juego en el primer arranque. Todo va a la flash.

## Broken Sword: La leyenda de los templarios (PC CD)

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
     [`tools/smk2gwv.py`](../tools/smk2gwv.py) de este repositorio; en Windows `python smk2gwv.py VIDEO.SMK`). Crea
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

## Broken Sword II: Las fuerzas del mal (PC CD)

Instalarlo, paso a paso:

1. El juego viene en dos CD. Copia las carpetas `clusters` de **los dos** en una sola carpeta
   `clusters` dentro de la carpeta del juego (los archivos que comparten son iguales;
   `music1.clu`/`speech1.clu` vienen del primer CD y `music2.clu`/`speech2.clu` del segundo),
   y la carpeta `sword2` de cualquiera de ellos. ScummVM reconoce el juego por
   `clusters/resource.tab`.
2. *Opcional, para los vídeos.* Como en el primer juego, los vídeos Smacker se convierten en
   un PC, una vez (mira el paso 3 de [Broken Sword](#broken-sword-la-leyenda-de-los-templarios-pc-cd), más arriba, para lo que hay que instalar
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

## Loom (CD con voces)

Copia los archivos del CD con su pista de audio como `track1.flac` (o `track1.mp3`) en la
misma carpeta: las voces y la música son esa única pista.

Usa `track1.flac` con tabla de búsqueda, no el MP3: cada frase es un salto dentro de esa
pista de casi una hora, y con un MP3 el juego se para varios segundos antes de cada una (ver
[Pistas de audio de CD](installation.es.md#pistas-de-audio-de-cd)).

## Gobliiins y Ween: The Prophecy

Estos dos no tienen save states de Retro-Go. Gobliiins se guarda con sus códigos de nivel;
Ween se guarda y se carga desde su propio menú, donde están también los jokers.

## Cruise for a Corpse

Los dos botones a la vez abren el menú del juego. *Save* guarda ahí **una sola** partida,
sin preguntar nada, y *Load* la recupera; para tener varias, usa los save states de
Retro-Go. El juego pide su protección anticopia (la rueda), que ScummVM no se salta.

## Operation Stealth

Igual que Cruise for a Corpse: los dos botones a la vez abren el menú del juego, donde
*Save game* guarda **una sola** partida y *Restore game* la recupera. *Backup Drive* no hace
nada aquí.

## Flight of the Amazon Queen

Copia `queen.1c` (la versión CD, gratuita: scummvm.org/games) o `queen.1` en la carpeta del
juego. TIME abre el diario del juego: toca una línea y luego *Guardar* (se llama "Save N",
porque no hay teclado) o *Recuperar*.

## Drascula: The Vampire Strikes Back

Copia los ficheros del juego (`Packet.001`, los demás `packet` y las pistas de música del CD)
en su carpeta; el juego es gratuito (scummvm.org/games). El `drascula.dat` de ScummVM va en el
zip de la versión y se copia a la carpeta del juego en el primer arranque. El primer arranque
también descomprime los `packet` en una carpeta `gwx` junto a ellos (63 MB, así que deja ese
espacio libre en la tarjeta); lo indica una barra de progreso y tarda varios minutos. Si la
carpeta tiene varios idiomas (la edición internacional), arranca en el idioma de la consola;
`language=en` (o `fr`, `de`, `it`) en el fichero `.scummvm` elige otro. TIME abre la pantalla
de guardar del juego: toca una línea (una vacía se llama "Partida N") y luego *Save* o *Load*.

## DreamWeb

Copia los ficheros del juego tal cual (`DREAMW*.*`, la carpeta de voces y la pista de música)
en su carpeta. El iconito de arriba a la derecha abre las opciones del juego: el del
disquete guarda y carga (una línea vacía se llama "PARTIDA N"). Los ordenadores del juego
piden escribir órdenes (`LIST`, `READ`…): GAME abre el teclado en pantalla.

## Teenagent

Copia los ficheros `.RES` del juego en su carpeta (el juego es gratuito: scummvm.org/games).
El `teenagent.dat` de ScummVM va en el zip de la versión y se copia a la carpeta del juego en
el primer arranque. El juego no tiene menú de guardar propio: guarda con los save states de
Retro-Go (no mientras hay una escena o una conversación).

## Inherit the Earth: Quest for the Orb

Copia los ficheros `.RSC` del juego (y `P2_A.iaf` / `P2_A.voc` si lo hay) en su carpeta. TIME
abre las opciones del juego: una partida nueva se llama con la fecha y la hora, que se puede dejar
o cambiar con el teclado de GAME. Las animaciones, voces y sprites se leen de la tarjeta según se
usan (el juego pide más memoria de la que tiene la consola). Con la traducción de fans al español,
el core muestra bien sus tildes y pone también en español los textos propios de ScummVM (subtítulos
de la intro, verbos, opciones, puzle); las demás versiones no cambian.

## Touché: The Adventures of the Fifth Musketeer

El juego es de 640x400 y se guarda a media
resolución, 320x200, la de la pantalla: no se pierde nada de lo que se ve, con la cuarta parte
de memoria. Los diálogos y el menú se dibujan con letras una vez y media más grandes, para que
se lean a ese tamaño.

- Copia los ficheros del CD tal cual: `TOUCHE.DAT` puede estar en la carpeta del juego o, como
  en el CD, en su carpeta `DATABASE`; los ficheros `OBJ` y `V…` van en la carpeta del juego.
- **Su música de CD tiene que estar en MP3**, `track02.mp3`…: el descodificador de Ogg Vorbis
  necesita 95 KB que las salas más grandes no dejan. Convierte las pistas `.ogg` con, por
  ejemplo, `ffmpeg -i track02.ogg track02.mp3`. Sin las pistas, el juego toca su propia música
  MIDI.

## The Neverhood (CD de Windows)

El juego es de 640x480 y se juega a media resolución, 320x240, la de la pantalla. Casi todo
son vídeos (cada paso de un sitio a otro es uno), y la consola no puede descodificarlos tal
como vienen, así que se convierten **una vez, en un PC**. Paso a paso:

1. **En tu PC**, pon los ficheros `.BLB` del CD en una carpeta: `A.BLB`, `C.BLB`, `HD.BLB`,
   `I.BLB`, `M.BLB`, `S.BLB` y `T.BLB`. El resto del CD no hace falta.
2. Instala Python 3, **numpy** (`python -m pip install numpy`) y **ffmpeg** (Windows:
   `winget install Gyan.FFmpeg`; macOS: `brew install ffmpeg`; Linux: `sudo apt install
   ffmpeg`). Después abre una ventana de terminal nueva, o todavía no los encuentra.
3. Convierte los vídeos con [`tools/nhfilms.py`](../tools/nhfilms.py) de este repositorio, pasándole esa carpeta:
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

## Juegos de Sierra (SCI)

King's Quest V y VI, Space Quest IV, Leisure Suit Larry 5, Freddy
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
