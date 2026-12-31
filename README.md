# SKY KEYS Dj Tony - Fase 1

## Compilar en tu PC (Windows 10/11)
Instala Visual Studio 2022 (carga "Desarrollo para el escritorio con C++"), CMake y Git. En esta carpeta:

    cmake -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release

VST3: build\SkyKeys_artefacts\Release\VST3\SKY KEYS Dj Tony.vst3
Copialo (la carpeta completa) a C:\Program Files\Common Files\VST3

## Compilar sin PC potente (GitHub)
Sube el contenido de esta carpeta a un repositorio (incluida la carpeta .github),
entra en Actions y ejecuta "Compilar SKY KEYS". Descarga el artefacto SkyKeys-Windows.

## Instalador
Con Inno Setup 6, despues de compilar: abre Installer\SkyKeys.iss y pulsa Compile.

## FL Studio
Options > Manage plugins > Find installed plugins. Busca SKY KEYS Dj Tony en Instrumentos.

## Samples
Ruta: Documentos\SkyKeys\Samples\<Categoria>\<Nombre del preset>\
Nombres: Piano_C3.wav, Piano_C3_v80.wav (capa hasta velocity 80), Pad_60.wav. C4 = nota MIDI 60.
Los loops se leen del propio WAV. Sin samples, cada preset usa un sonido generado por codigo.
Tambien puedes arrastrar WAV sobre la ventana (usa el instrumento standalone o el plugin).

## Estado real
- Los 500 presets son 500 configuraciones de parametros; los samples los pones tu.
- MIDI Learn: clic derecho en una perilla y mueve un control.
