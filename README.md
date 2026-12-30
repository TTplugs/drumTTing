# drumTTing · LV2 para S2400

Síntesis de percusión con transición entre disparos (XFade) y sobremuestreo opcional (OS2x). Conserva los 30 mandos anteriores.

[Panel y prueba de escucha](docs/drumTTing.md) · [Mediciones R1](docs/drumTTing-resultados.txt)

> Algunos ajustes de Rimshot y Clap alcanzaron el límite de salida. Baja el nivel antes de probarlos.

## Compilación e instalación

En Linux ARM64 con GNU Make, GCC, G++, pkg-config y las cabeceras de desarrollo LV2, ejecuta desde una copia limpia del repositorio

```sh
make -j1 all
```

Las carpetas `.lv2` se encuentran en la raíz del proyecto. Copia al directorio de plugins de la tarjeta la carpeta de cada plugin que quieras probar con su biblioteca `.so`, `manifest.ttl` y el otro archivo `.ttl`. Guarda la versión anterior fuera de la ruta de búsqueda para evitar duplicar la URI. Vuelve a escanear los plugins y empieza con el volumen bajo.

## Comprobaciones

Los binarios ARM64 de R1 se probaron en QEMU a 44,1 y 48 kHz. Las guías recogen los ajustes de escucha y las mediciones. Queda por comprobar el panel, el sonido y el consumo de CPU en la S2400 física.

[README de la versión anterior](https://github.com/TTplugs/drumTTing/blob/6edaf3051033efee23e68ac3b2e02498eb9e3a6d/README.md)
