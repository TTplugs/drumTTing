# drumTTing · R1 para S2400

Síntesis de percusión con transición entre disparos (XFade) y sobremuestreo opcional (OS2x). Conserva los 30 mandos anteriores.

[Compilación e instalación](../README.md) · [Mediciones R1](drumTTing-resultados.txt)

## Prueba de escucha

1. Carga los valores de Punchy Kick, Metallic Perc o Cowbell de las tablas de abajo. Usa dos golpes seguidos y cambia XFade en la página 8. A 0 ms el ataque es duro. A 0,50 ms la cola anterior conserva su filtro y se funde con el nuevo ataque. Prueba 0 ms con los dos hi-hats. XFade admite hasta 1,50 ms, el tiempo de caída más corto del clic. Es una elección de diseño.
2. Compara OS2x apagado y encendido sobre Metallic Perc. Cambia entre golpes, ya que el cambio reinicia el filtro de sobremuestreo. OS2x duplica la frecuencia de cálculo del oscilador, FM, quinta, filtro y Drive. El ruido y el clic se generan a frecuencia normal. La reducción a la frecuencia original utiliza un filtro de 33 coeficientes antes de Comp y Clip. El filtro introduce unos 8 muestras de retardo. OS2x viene desactivado.
3. Prueba MixOsc, MixClk y MixN por separado. Un valor negativo lleva la fuente al filtro, cero la silencia y uno positivo la envía directamente al amplificador. Para comparar Click, pon MixClk y ClkLvl a 1 y las otras mezclas a cero. Prueba Click en 0, 0,5 y 1 para escuchar el golpe grave, el toque de madera y la punta ruidosa.
4. Dispara notas de distinta altura con igual velocidad. La afinación la determinan Pitch, Range, Oct y las modulaciones. FMrst sigue controlando el reinicio de la fase de FM.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Wave | Oct | Pitch | Range |
| 2 | PBend | PEnv | OscDec | Fifth |
| 3 | FMamt | FMfreq | FMrst | FType |
| 4 | Cutoff | Reso | FBend | FTime |
| 5 | Click | ClkLvl | NColor | NDec |
| 6 | NLevel | MixOsc | MixClk | MixN |
| 7 | VcaDec | Drive | Gain | Vel |
| 8 | Comp | Clip | XFade | OS2x |

## Recetas de partida

Los primeros 30 mandos mantienen sus posiciones y los valores originales. Para las opciones binarias, 0 corresponde a Low, Off o Pink y 1 a High, On o Blue. Los dos mandos nuevos parten de XFade a 0,50 ms y OS2x a 0.

| Mando | Kick | Punchy Kick | Dusty Kick |
|---|---|---|---|
| Wave | 0.25 | 0.2 | 0.2 |
| Oct | 0 | 0 | 0 |
| Pitch | 55 | 50 | 52 |
| Range | 0 | 0 | 0 |
| PBend | 36 | 40 | 30 |
| PEnv | 45 | 30 | 40 |
| OscDec | 700 | 500 | 600 |
| Fifth | 0 | 0 | 0 |
| FMamt | 0 | 0 | 0 |
| FMfreq | 100 | 100 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 0 | 0 | 0 |
| Cutoff | 12000 | 10000 | 2500 |
| Reso | 0.1 | 0 | 0.1 |
| FBend | 0 | -12 | -8 |
| FTime | 100 | 60 | 120 |
| Click | 0.4 | 0.3 | 0.35 |
| ClkLvl | 0.6 | 0.8 | 0.5 |
| NColor | 0 | 0 | 0 |
| NDec | 80 | 60 | 120 |
| NLevel | 0 | 0.05 | 0.12 |
| MixOsc | 0.9 | 0.95 | 0.75 |
| MixClk | 0.25 | 0.4 | 0.25 |
| MixN | 0 | -0.1 | -0.35 |
| VcaDec | 700 | 500 | 650 |
| Drive | 0.3 | 0.45 | 0.35 |
| Gain | -3 | -3 | -3 |
| Vel | 0.7 | 0.8 | 0.7 |
| Comp | 0 | 0.3 | 0 |
| Clip | 0 | 0.1 | 0.08 |

| Mando | Snare | Rimshot | Closed Hat |
|---|---|---|---|
| Wave | 0.3 | 0.5 | 0.75 |
| Oct | 0 | 0 | 0 |
| Pitch | 180 | 350 | 400 |
| Range | 0 | 0 | 1 |
| PBend | -12 | -6 | 0 |
| PEnv | 25 | 8 | 5 |
| OscDec | 200 | 80 | 80 |
| Fifth | 0 | 0 | 0 |
| FMamt | 0 | 0.15 | 0 |
| FMfreq | 100 | 700 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 0.45 | 0.5 | 1 |
| Cutoff | 4000 | 5000 | 7000 |
| Reso | 0.2 | 0.35 | 0.15 |
| FBend | -6 | 0 | 0 |
| FTime | 80 | 50 | 50 |
| Click | 0.5 | 0.7 | 0.6 |
| ClkLvl | 0.7 | 0.9 | 0.4 |
| NColor | 0 | 1 | 1 |
| NDec | 220 | 40 | 60 |
| NLevel | 0.75 | 0.3 | 0.85 |
| MixOsc | 0.2 | -0.6 | 0.3 |
| MixClk | 0.35 | 0.7 | 0.2 |
| MixN | -0.8 | -0.5 | -0.9 |
| VcaDec | 350 | 90 | 65 |
| Drive | 0.25 | 0.2 | 0.15 |
| Gain | -3 | -3 | -3 |
| Vel | 0.8 | 0.9 | 0.7 |
| Comp | 0 | 0 | 0 |
| Clip | 0.05 | 0.1 | 0 |

| Mando | Open Hat | Tom | Floor Tom |
|---|---|---|---|
| Wave | 0.75 | 0.2 | 0.15 |
| Oct | 0 | 0 | -1 |
| Pitch | 400 | 95 | 65 |
| Range | 1 | 0 | 0 |
| PBend | 0 | 18 | 24 |
| PEnv | 5 | 90 | 120 |
| OscDec | 500 | 950 | 1200 |
| Fifth | 0 | 0 | 1 |
| FMamt | 0 | 0 | 0 |
| FMfreq | 100 | 100 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 1 | 0 | 0 |
| Cutoff | 5000 | 8000 | 6000 |
| Reso | 0.2 | 0.1 | 0 |
| FBend | 0 | 0 | 0 |
| FTime | 100 | 100 | 150 |
| Click | 0.6 | 0.3 | 0.25 |
| ClkLvl | 0.3 | 0.25 | 0.3 |
| NColor | 1 | 0 | 0 |
| NDec | 700 | 80 | 80 |
| NLevel | 0.85 | 0 | 0 |
| MixOsc | 0.25 | 0.9 | 0.9 |
| MixClk | 0.15 | 0.3 | 0.3 |
| MixN | -0.85 | 0 | 0 |
| VcaDec | 700 | 900 | 1100 |
| Drive | 0.15 | 0.2 | 0.2 |
| Gain | -3 | -3 | -3 |
| Vel | 0.7 | 0.7 | 0.6 |
| Comp | 0 | 0 | 0 |
| Clip | 0 | 0 | 0 |

| Mando | Metallic Perc | Cowbell | Clap |
|---|---|---|---|
| Wave | 0.55 | 0.6 | 0 |
| Oct | 0 | 0 | 0 |
| Pitch | 200 | 562 | 200 |
| Range | 1 | 0 | 0 |
| PBend | 0 | 0 | 0 |
| PEnv | 10 | 5 | 5 |
| OscDec | 350 | 400 | 100 |
| Fifth | 1 | 1 | 0 |
| FMamt | 0.7 | 0.5 | 0 |
| FMfreq | 1700 | 845 | 100 |
| FMrst | 1 | 1 | 1 |
| FType | 0.5 | 0.5 | 0.5 |
| Cutoff | 6000 | 3500 | 1800 |
| Reso | 0.45 | 0.5 | 0.35 |
| FBend | 0 | 0 | 0 |
| FTime | 100 | 200 | 60 |
| Click | 0.5 | 0.6 | 0.55 |
| ClkLvl | 0.3 | 0.4 | 0.5 |
| NColor | 1 | 1 | 0 |
| NDec | 80 | 80 | 150 |
| NLevel | 0 | 0 | 0.9 |
| MixOsc | -0.8 | -0.85 | 0 |
| MixClk | 0.4 | 0.5 | 0.6 |
| MixN | 0 | 0 | -0.9 |
| VcaDec | 280 | 500 | 160 |
| Drive | 0.2 | 0.15 | 0.3 |
| Gain | -3 | -3 | -3 |
| Vel | 0.7 | 0.7 | 0.85 |
| Comp | 0 | 0 | 0 |
| Clip | 0.05 | 0.08 | 0.12 |

## Pruebas

Dos compilaciones idénticas para Linux ARM64. En QEMU a 44,1 y 48 kHz se probaron las doce recetas, el disparo en una muestra concreta, la independencia de la altura MIDI y la equivalencia entre un bloque de dos golpes y los mismos eventos repartidos en dos bloques. Las tres rutas dieron salida con signo negativo y positivo y silencio en el centro. La comprobación de fallo de reserva y reintento se hizo con una copia instrumentada.

Salto medio absoluto entre la muestra anterior y la del disparo, con doce redisparos a 48 kHz. La medida incluye el propio ruido del sonido. No mide por sí sola el clic percibido.

| Receta | XFade 0 ms | XFade 0,50 ms |
|---|---|---|
| Kick | 0.54266 | 0.02663 |
| Punchy Kick | 0.68859 | 0.05320 |
| Dusty Kick | 1.07561 | 0.00116 |
| Snare | 0.20585 | 0.02529 |
| Rimshot | 0.64155 | 0.12049 |
| Closed Hat | 0.51507 | 0.77652 |
| Open Hat | 0.45088 | 0.62249 |
| Tom | 0.60453 | 0.00450 |
| Floor Tom | 0.51833 | 0.00090 |
| Metallic Perc | 1.10288 | 0.11316 |
| Cowbell | 0.36544 | 0.01212 |
| Clap | 0.41690 | 0.04180 |

La quinta empieza a atenuarse al alcanzar el 90 % de Nyquist y desaparece al llegar a Nyquist. A 48 kHz, con fundamental de 18 kHz, el componente reflejado a 21 kHz pasó de −22,61 dBFS en la versión anterior a −106,64 dBFS en R1. Con fundamental de 10 kHz y Drive en 0,8, el componente a 18 kHz pasó de −24,43 a −71,53 dBFS al activar OS2x. Con FM a 6 kHz y profundidad 0,5 el componente de 12 kHz pasó de −27,41 a −41,05 dBFS. Son mediciones puntuales y pueden incluir bandas musicales de FM.

En [el registro de medidas](drumTTing-resultados.txt), KIT sigue el orden de las tablas desde cero. jump y peak comparan ataque duro y fundido. FOLD indica la versión anterior, R1 normal y R1 con OS2x. La referencia ARM64 usada tenía SHA-256 5c232e3381f3487707f0b0c3cd6aea91d5d3ad0f6db8b7cdce662f7de3ea25b3.

Falta comprobar el panel, la escucha y el coste de OS2x en la tarjeta física.

Código base [TTplugs/drumTTing](https://github.com/TTplugs/drumTTing/tree/6edaf3051033efee23e68ac3b2e02498eb9e3a6d).
