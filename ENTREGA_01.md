# Asignacion 1 — Splash y datos reales

Rama: `assignment/01-splash-events`. Parte del template original de `main`.
Esta rama resuelve solamente la asignacion 1; las otras cuatro deben comenzar
desde `main` en sus propias ramas, segun `ASSIGNMENTS.md`.

## Comportamiento

- Arranca con la luz apagada y la lleva a 100% en 800 ms con `lv_anim_t` y LEDC.
- Muestra `ESP MONITOR` y las cuatro fases de `Iniciando...` en bucle.
- Espera indefinidamente un toque en cualquier punto, incluso sobre los textos.
- El toque abre Home: arco de bateria, temperatura interna del chip y uptime.
- Home toma datos reales inmediatamente al entrar y cada 1000 ms con `lv_timer`.
- El arco es rojo hasta 20%, amarillo hasta 50% y verde por encima de 50%.
- Al salir de Home se elimina su timer; no se crean tareas FreeRTOS propias.

El porcentaje de bateria es una **estimacion lineal** entre 3.0 V y 4.2 V,
limitada a 0..100%. Conserva el divisor de tension x3 del BSP original.
La carga, el consumo y la ausencia de bateria pueden afectar la estimacion;
el ADC por si solo no identifica de forma fiable una bateria desconectada.
Ante un error de lectura o falta de calibracion se muestra `--%`.
La temperatura corresponde al **chip**, no al ambiente. Si el driver falla
o la lectura esta fuera de su rango se muestra `No disponible`.

## Archivos principales

- `components/lvgl_ui/screens/scr_splash.c`: eventos, puntos y fade.
- `components/lvgl_ui/screens/scr_home.c`: widgets y lecturas cada segundo.
- `components/esp_bsp/bsp_temperature.c`: sensor interno con driver de IDF 5.2.
- `components/esp_bsp/bsp_battery.c`: lectura calibrada y errores explicitos.
- `components/lvgl_ui/lvgl_ui.c`: arranque dentro de un callback LVGL.
- `tests/headless/`: pruebas con LVGL real y perifericos simulados.

Se conserva `components/lvgl_ui/ui/` sin modificaciones. Esta entrega crea
los widgets en los controladores de pantalla; el export de demostracion queda
inactivo. No se necesita editar ni exportar SquareLine para usar esta rama.
Si se quiere editar visualmente el diseno en SquareLine, hay que recrearlo alli
y conectar sus objetos a estos controladores.

## Compilar

Abrir esta carpeta en VS Code y elegir **Dev Containers: Reopen in Container**.
En el terminal del contenedor:

```sh
idf.py build
```

El `sdkconfig` incluido ya selecciona ESP32-S3, flash de 16 MB, la tabla
`partitions.csv` y 64 KB para LVGL. `sdkconfig.defaults` conserva estos ajustes
cuando se regenera la configuracion. Para regenerar se puede usar
`idf.py -B build-clean -D SDKCONFIG=sdkconfig.clean build`.

Tambien se corrige el limite SPI a bytes RGB565 y se configura el ST7789 para
recibir pixels little-endian, consistente con `LV_COLOR_16_SWAP=0`.

## Cargar en Windows

El ZIP incluye `firmware/` con los tres binarios y `flash.ps1`. Conectar la placa
por USB y consultar el puerto en Administrador de dispositivos > Puertos.
Cerrar cualquier monitor serie antes de cargar.

Desde PowerShell, en la carpeta descomprimida (reemplazar `COM3` por el real):

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install esptool==4.7.0
.\flash.ps1 -Port COM3 -Python .\.venv\Scripts\python.exe
```

Si la politica local impide ejecutar el script, se puede invocar puntualmente:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\flash.ps1 -Port COM3 -Python .\.venv\Scripts\python.exe
```

El script escribe firmware, bootloader y tabla de particiones; no ejecuta
`erase_flash`. La carga reemplaza la aplicacion que ya tenga la placa.
Si no conecta, mantener BOOT, pulsar y soltar RESET, soltar BOOT y reintentar.
Los binarios futuros compilados con `idf.py build` quedan en `build/`; el script
permite usarlos con `-UseBuild`.

## Verificacion

Pruebas automatizadas sin placa (Linux / contenedor, despues de `idf.py build`):

```sh
cmake -S tests/headless -B build/headless -G Ninja
cmake --build build/headless -j 2
ctest --test-dir build/headless --output-on-failure
```

Estas pruebas comprueban espera del splash, fade de 800 ms, cinco puntos
de toque mediante el input real de LVGL, refresco de 1 s, uptime mayor de 24 h,
limites de porcentaje, errores de sensores y cierre del timer al salir.
Los sensores del test son simulados; el firmware utiliza ADC y sensor reales.

Pendiente de comprobar en la placa fisica:

1. El fade es visible y la pantalla muestra colores correctos.
2. El splash permanece hasta tocarlo; probar centro, textos y esquinas.
3. Los valores de temperatura, tension y uptime cambian cada segundo.
4. La tension medida es coherente con la bateria conectada.
5. Los ejes tactiles corresponden a la rotacion de pantalla de 90 grados.

No se considera validado el hardware solamente por compilar o pasar el test.
