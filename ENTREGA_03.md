# Asignacion 3 — Sensor, graficos y alertas

Rama independiente: `assignment/03-freertos-charts`, creada desde `main`.
No depende de commits de las asignaciones 1 o 2.

## Implementacion

| Requisito | Implementacion |
|---|---|
| Temperatura real cada 500 ms | Componente `sensor_sampler`, driver interno de IDF y `vTaskDelayUntil` |
| Cola inter-tarea | `UI_UPDATE_TEMPERATURA`, entero con centesimas mediante `intptr_t` |
| Contexto seguro | `telemetry_assert_ui_context()` protege consumidor y vistas; test de aborto desde otro contexto |
| Medidor | `lv_meter`, escala 20..100 C, rangos de color y aguja con easing de 350 ms |
| Alerta inline | Arco exterior y texto verde/amarillo/rojo; no abre modales ni fuerza navegacion |
| Serie temporal | `lv_chart`, SHIFT, 120 muestras, una por cada lectura valida |
| Estadisticas | Minimo, maximo y promedio del mismo buffer circular de 120 muestras |
| Cursor tactil | Valor exacto en centesimas y uptime del punto; sigue la muestra mientras permanece en el buffer |
| Historial | Tabla con uptime, temperatura y nivel de los ultimos 10 eventos; descarta el mas antiguo |
| Umbral | Slider 30..85 C; critico = alerta +15 C; actualiza estado y rangos en el siguiente tick de 20 ms |

Se registran entradas en alerta y cambios de nivel, no cada muestra que sigue
en el mismo estado. Una recuperacion permite registrar un nuevo evento futuro.
Cambiar el umbral tambien puede producir una nueva transicion con el ultimo
dato valido. Los timestamps son el uptime al detectar el evento en la UI.

La temperatura es **interna del chip**, no del ambiente. El driver usa el rango
20..100 C. Ante errores se muestra `No disponible`; no se inventan muestras.
Los 120 puntos corresponden aproximadamente a un minuto mientras las lecturas
sean validas y no se pierdan comandos. Los primeros espacios del grafico quedan
vacios hasta disponer de suficientes muestras y no admiten seleccion.

El componente productor no incluye ni depende de LVGL. Su callback solo
encola datos. La tarea de LVGL drena la cola y actualiza el modelo y los widgets.
La cola tiene profundidad 16 y registra un warning si se llena.

Las cuatro pantallas se recorren con la barra inferior. El export original
`components/lvgl_ui/ui/` queda intacto; los controladores construyen la UI.
Se conservan flash 16 MB, tabla `partitions.csv` y 64 KB de heap LVGL.

## Compilacion y tests

Dentro del Dev Container ESP-IDF 5.2:

```sh
idf.py build
cmake -S tests/headless -B build/headless -G Ninja
cmake --build build/headless -j 4
ctest --test-dir build/headless --output-on-failure
```

Los tests usan **LVGL real** y perifericos simulados:

Validacion realizada: compilacion ESP-IDF 5.2 correcta y **2/2 tests aprobados**.

1. `sensor_charts_alerts`: cola, signed payloads, buffer de 120, estadisticas,
   seleccion real por toque, indices invalidos, cursor tras scroll, historial
   de 10 eventos, umbral efectivo sin esperar otra muestra, errores del sensor
   y assert al consumir desde una tarea distinta de LVGL.
2. `producer_500ms`: ejecuta el codigo real del productor con drivers/ticks
   simulados; comprueba conversion a centesimas, periodo fijo de 500 ms y NaN.

## Cargar en Windows

Con esptool 4.7.0, reemplazando COM3 por el puerto de la placa:

```powershell
python -m esptool --chip esp32s3 -p COM3 -b 460800 --before default_reset --after hard_reset write_flash --flash_mode dio --flash_size 16MB --flash_freq 80m 0x0 build/bootloader/bootloader.bin 0x8000 build/partition_table/partition-table.bin 0x10000 build/esp32s3_lvgl_template.bin
```

El ZIP contiene estos tres binarios en `firmware/`: reemplazar las rutas del
comando por `firmware/bootloader.bin`, `firmware/partition-table.bin` y
`firmware/esp32s3_lvgl_template.bin`.

## Comprobacion fisica pendiente

Verificar lectura real, ejes tactiles, aguja fluida, grafico durante mas de un
minuto y seleccion de puntos. Bajar/subir el umbral permite comprobar alertas
sin modificar el codigo. La alerta debe mantener la pantalla actual; el
historial debe poder recorrerse mediante scroll. Los tests y la compilacion
no sustituyen esta prueba en la placa.
