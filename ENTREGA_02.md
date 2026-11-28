# Asignacion 2 — Gestos, BOOT y brillo

Rama independiente: `assignment/02-gestures-button`, creada desde `main`.

## Funciones

- Home, Sistema y Ajustes se recorren con swipe horizontal o la barra inferior.
- La barra se crea una sola vez en `lv_layer_top()` y marca la seccion activa.
- El boton fisico **BOOT (GPIO0, activo bajo)** usa `espressif/button` 4.2.1.
  Su callback solo envia `UI_UPDATE_BUTTON`. En LVGL, la cola alimenta un
  dispositivo keypad vinculado a `lv_group` y ejecuta la accion contextual.
- Home muestra bateria estimada por ADC, temperatura del chip, uptime y un
  icono de estado: normal <55 C, alerta >=55 C, critico >=70 C.
- Sistema muestra modelo/revision, CPU, heap libre, minimo observado, IDF y flash.
- BOOT refresca Home, reinicia el minimo en Sistema o restaura Ajustes.
- Ajustes permite brillo 10..100% (por defecto 80%), timeout de 30 segundos
  (activado por defecto) y muestra fecha/hora de compilacion.
- Tras apagarse por inactividad, un toque o BOOT restaura el brillo configurado.
- Arrastrar el slider no cambia de pantalla. Se ignoran gestos mientras un
  objeto esta haciendo scroll.

El minimo de heap es un registro propio desde el arranque/ultimo reset; el
minimo global de ESP-IDF no se puede reiniciar. El porcentaje de bateria es una
estimacion lineal 3.0..4.2 V con el divisor x3 del BSP original. No identifica
de forma fiable una bateria desconectada. La temperatura es del chip.

No se crean tareas de aplicacion. El componente de botones usa su timer y
LVGL su tarea habitual. El export de `components/lvgl_ui/ui/` queda intacto;
los controladores construyen sus widgets sin necesitar SquareLine.

## Compilar y probar

En el Dev Container de ESP-IDF 5.2:

```sh
idf.py build
cmake -S tests/headless -B build/headless -G Ninja
cmake --build build/headless -j 4
ctest --test-dir build/headless --output-on-failure
```

El test usa LVGL real y perifericos simulados para comprobar swipes, barra
persistente, cola/keypad de BOOT, estados, brillo, defaults, timeout y despertar.
El firmware lee los perifericos reales. Se mantienen LVGL 8.4.0 y las versiones
de `dependencies.lock`; flash 16 MB y tabla `partitions.csv`.

Validacion realizada: compilacion ESP-IDF 5.2 correcta y **1/1 test aprobado**.

Para cargar en Windows con esptool 4.7.0 (cambiar COM3):

```powershell
python -m esptool --chip esp32s3 -p COM3 -b 460800 --before default_reset --after hard_reset write_flash --flash_mode dio --flash_size 16MB --flash_freq 80m 0x0 build/bootloader/bootloader.bin 0x8000 build/partition_table/partition-table.bin 0x10000 build/esp32s3_lvgl_template.bin
```

Si se usa el ZIP de entrega, los tres binarios estan en `firmware/`: reemplazar
las rutas `build/...` por `firmware/bootloader.bin`,
`firmware/partition-table.bin` y `firmware/esp32s3_lvgl_template.bin`.

## Verificacion en placa pendiente

Comprobar ejes tactiles, cambio fisico del brillo, lecturas reales, acciones de
BOOT y apagado/despertar. Pulsar BOOT despues de arrancar; mantenerlo durante
un reset entra en el cargador del chip. No se considera probado el hardware
solo por compilar y pasar los tests.
