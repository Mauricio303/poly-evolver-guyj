# Poly Evolver — Dave Smith Instruments Clone (Guy J / Lost & Found Edition)

![Poly Evolver Hardware UI](docs/poly_evolver_ui.png)

Plugin nativo **VST3 / AU / Standalone** en **C++20 + JUCE 8**, modelado fielmente a partir de la arquitectura híbrida analógico-digital y estética física del legendario **Dave Smith Instruments Poly Evolver Keyboard**, con un banco curado de **48 presets estilo Guy J / Lost & Found / Bedrock / Sudbeat**.

---

## Arquitectura Fiel al Dave Smith Poly Evolver

### 1. Cuatro Osciladores Híbridos por Voz (2 Analógicos + 2 Digitales)
- **Osc 1 & Osc 2 (Analog DCO — estilo CEM3396):** Núcleo PolyBLEP libre de aliasing con formas `Sawtooth`, `Triangle`, `Saw/Tri Mix`, `Pulse (PWM)`, **Hard Sync** (`Osc 1 -> Osc 2` con precisión sub-muestra) y **Osc Slop** (deriva orgánica de afinación y tolerancias por tarjeta de voz).
- **Osc 3 & Osc 4 (Digital Prophet VS Wavetables):** Banco de **32 wavetables estilo Prophet VS / Evolver** (bells, vocal formants, choir, fifth stacks, crystalline glass, metallic, digital bass, FM bells, acid formants) con morphing continuo o escalonado (`Step VS`), **textura DAC de 12 bits (`12B Grit`)**, **FM Lineal mutua (`4->3` y `3->4`)** y **Ring Modulation (`3x4`)**.
- **Generador de Ruido** pre-filtro.

### 2. Filtro Dual-Estéreo Curtis LPF + HPF Estéreo
- **Curtis Lowpass Filter (ZDF 2-Pole 12 dB / 4-Pole 24 dB):** Topología Zero-Delay Feedback con saturación analógica cálida entre etapas, auto-oscilación musical en resonancia alta, **Filter Split L/R** (desplaza el corte entre canal izquierdo y derecho para amplitud estéreo masiva), Key Tracking y **Audio-Rate Cutoff FM** (`Osc 1 -> Cutoff`).
- **Stereo Highpass Filter (2-Pole):** Enrutable **Pre-Delay** o **Post-Delay**, tal como en el hardware original.

### 3. Modulación Profunda
- **3 Envolventes por voz:** Filter ADSR, VCA/Amp ADSR (con VCA Initial Level para drones) y **Envelope 3 (DADSR)** asignable a 37 destinos.
- **4 LFOs independientes por voz:** `Triangle`, `Rev Saw`, `Sawtooth`, `Square`, `Random S&H`, sincronizables al BPM del DAW y con Key Sync.
- **Matriz de Modulación de 4 slots:** `Velocity`, `Mod Wheel (CC1)`, `Aftertouch`, `Pitch Bend`, `Note Number`, `Env 3`, `LFO 1–4`, `Seq Track 1–4`.

### 4. Secuenciador Polimétrico de 4 Tracks × 16 Pasos
- 4 pistas independientes de 16 pasos con destino y cantidad propia (Pitch, Cutoff, Resonancia, Filter Split, Osc Shape, FM, Pan, Delay, Distorsión, etc.).
- Soporta **Rest (`---`)** y **Reset (`RST`)** por pista haciendo clic derecho en cualquier paso — permitiendo **polimetrías reales** (ej. 16 pasos en Cutoff × 12 en Resonancia × 7 en Stereo Split), clave del groove hipnótico de Guy J.
- Botón **GUY J GROOVE GEN** para generar grooves menores/polimétricos instantáneos.

### 5. Sección de Efectos Estéreo Evolver
- **Delay Estéreo de 3 Taps sincronizable al BPM** (con pan, nivel y división rítmica independiente por tap), **Feedback 1** (normal) y **Feedback 2** (cross-feedback con filtro paso alto para ecos dub progresivos limpios).
- **Tuned Feedback / Grunge Line** (resonador comb afinado característico del Evolver).
- **Distortion** analógica asimétrica y **Output Hack** (bitcrusher + sample-rate reduction).
- **Lush Space** (difusión estéreo Hadamard FDN opcional para pads progresivos listos para mezcla).

---

## Banco de 48 Presets Estilo Guy J / Progressive House (4 Bancos × 12)

| # | Preset | Categoría | Carácter Sonoro |
|---|---|---|---|
| 01 | **GJ 01 - Lost & Found Rolling Seq** | Sequence | Secuencia polimétrica 16/12 de Curtis LPF + VS Bell + paneo estéreo |
| 02 | **GJ 02 - Tel Aviv Dusk Arp** | Sequence | Arpegio aéreo Prophet VS con ecos estéreo 1/8 con puntillo |
| 03 | **GJ 03 - Esperanza Pulse** | Sequence | Groove polimétrico 16/9/7 con FM 4->3 y Filter Split móvil |
| 04 | **GJ 04 - Midnight Acidic Groove** | Sequence | Secuencia ácida líquida 2-pole con Grunge Feedback |
| 05 | **GJ 05 - Hypnotic Sub-Sequence** | Sequence | Bajo rodante oscuro con movimiento sutil de HPF |
| 06 | **GJ 06 - Shimmering VS Pluck Seq** | Sequence | Armónicos cristalinos VS bailando entre los 3 taps del delay |
| 07 | **GJ 07 - Bedrock Deep Analog Bass** | Bass | Bajo sub-analógico sólido con 2 DCOs + filtro Curtis 4-pole |
| 08 | **GJ 08 - Progressive Moogy Pluck** | Bass | Pluck percusivo cálido con transiente amaderado VS |
| 09 | **GJ 09 - Reese Hybrid Growl** | Bass | Unison de 4 voces analógico + VS Growl con Split estéreo |
| 10 | **GJ 10 - Dubby Sub-Chord Bass** | Bass | Sub-acorde en quintas oscuro para grooves profundos |
| 11 | **GJ 11 - The Trees & The Sea Pad** | Pad | Pad híbrido amplio con coro VS, cuerdas analógicas y 4 LFOs |
| 12 | **GJ 12 - 1000 Words Horizon** | Pad | Pad emocional con halo sutil de Tuned Feedback |
| 13 | **GJ 13 - Sunrise Afterhours Drone** | Pad | Drone hipnótico evolutivo con 4 LFOs libres y toque de Output Hack |
| 14 | **GJ 14 - Melancholic Analog Strings** | Pad | Cuerdas estilo Sequential con Osc Slop orgánico |
| 15 | **GJ 15 - Glacial VS Choir Wash** | Pad | Colchón vocal/cristalino Prophet VS para breakdowns |
| 16 | **GJ 16 - Emotional Progressive Lead** | Lead | Lead expresivo mono-legato con glide, vibrato y ecos estéreo |
| 17 | **GJ 17 - Nostalgic Poly Brass Lead** | Lead | Brass polifónico cálido con bloom de pitch en Env 3 |
| 18 | **GJ 18 - FM Bell Melodic Hook** | Lead | Gancho melódico FM campana sobre triángulo analógico |
| 19 | **GJ 19 - Acidic Resonance Lead** | Lead | Lead agresivo con Hard Sync en Osc 2 y resonancia Curtis |
| 20 | **GJ 20 - Lost Dub Minor Stab** | Stab / FX | Acorde dub menor empapado en delay de 3 taps cross-feedback |
| 21 | **GJ 21 - Crystalline Metallic Perc** | Stab / FX | Percusión metálica psicodélica con Tuned Feedback + Ring Mod |
| 22 | **GJ 22 - Dark Underground Chord** | Stab / FX | Acorde oscuro 12-bit con barrido de HPF |
| 23 | **GJ 23 - Psychedelic Feedback Swell** | Stab / FX | Riser/swell resonante para subidas de breakdown |
| 24 | **GJ 24 - Init Poly Evolver** | Init | Patch limpio inicializado para diseño sonoro desde cero |
| 25 | **GJ 25 - Lamur Hypnotic Arp** | Sequence | Arpegio rodante 16/11 con brillo VS Flute y ecos 1/8 con puntillo |
| 26 | **GJ 26 - Armadillo Polyrhythm** | Sequence | Groove polimétrico 16/11/7 de cutoff, morphing wavetable y paneo |
| 27 | **GJ 27 - Heliscope Modular Seq** | Sequence | Secuencia modular con Hard Sync Osc 2, FM metálica y ping-pong |
| 28 | **GJ 28 - Small Alarms Pulse** | Sequence | Pulso medio-grave resonante 2-pole con PWM y envíos dub |
| 29 | **GJ 29 - Sudbeat Night Driver** | Sequence | Línea de bajo rodante oscura con saltos de octava estilo Sudbeat |
| 30 | **GJ 30 - Dandelion Shimmer Arp** | Sequence | Arpegio cristalino de campana VS + marimba para subidas emotivas |
| 31 | **GJ 31 - Mirage Rolling Sub** | Bass | Sub-bajo progressive ultra limpio con pegada analógica Curtis |
| 32 | **GJ 32 - Lost & Found Warm Pluck** | Bass | Pluck analógico redondo para acordes y arpegios progresivos |
| 33 | **GJ 33 - Memento Deep Mid-Bass** | Bass | Bajo híbrido con carácter y Filter Split estéreo animado por LFO |
| 34 | **GJ 34 - Cordoba Underground Sub** | Bass | Sub-bajo profundo con sutil capa armónica de quinta VS |
| 35 | **GJ 35 - Woody Analog Marimba Bass** | Bass | Bajo pluck orgánico mezclando triángulo analógico y VS Marimba |
| 36 | **GJ 36 - Drifting Memory Pad** | Pad | Pad de breakdown ultra amplio con morphing vocal y coro VS |
| 37 | **GJ 37 - Last Standing Horizon** | Pad | Pad melancólico de atardecer con filtro 2-pole aireado y Tuned FB |
| 38 | **GJ 38 - Early Morning Mist** | Pad | Colchón ambiental paso-alto con VS Air Breath y shimmer cristalino |
| 39 | **GJ 39 - Nirvana Analog Choir** | Pad | Coro híbrido aterciopelado con morphing lento en Env 3 y Osc Slop |
| 40 | **GJ 40 - Deep Sea Sub-Pad** | Pad | Cama grave/media de tensión progresiva para mezclas largas de 32 compases |
| 41 | **GJ 41 - August Melodic Lead** | Lead | Lead progresivo emotivo con glide sedoso, vibrato y delay amplio |
| 42 | **GJ 42 - Save Me Poly Keys** | Lead | Teclas polifónicas nostálgicas estilo Sequential con transiente 12-bit |
| 43 | **GJ 43 - Geko Liquid Acid Hook** | Lead | Lead ácido líquido 4-pole con Audio-Rate Cutoff FM y drive |
| 44 | **GJ 44 - High Euphoric Synth Lead** | Lead | Lead Unison de 4 voces enorme para drops de hora pico |
| 45 | **GJ 45 - Velvet Glass Rhodes** | Lead | Piano eléctrico FM/VS soñador con autopan estéreo y eco 1/8 con puntillo |
| 46 | **GJ 46 - Veko Dub Echo Chord** | Stab / FX | Stab menor-9 underground empapado en cross-feedback HPF estéreo |
| 47 | **GJ 47 - Mod Tuned Resonator Hit** | Stab / FX | Hit psicodélico con Tuned Feedback + Grunge y cola estéreo |
| 48 | **GJ 48 - Breakdown Tension Riser** | Stab / FX | Riser auto-oscilante Curtis + Osc 2 Sync + ruido para subidas épicas |

---

## Compilación (macOS, Windows y Linux)

Requiere **CMake >= 3.22** y un compilador **C++20**. JUCE 8.0.9 se descarga automáticamente vía `FetchContent`.

### macOS (AU + VST3 + Standalone — Ableton Live / Logic Pro)
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```
Los plugins compilados quedarán en:
- `build/PolyEvolverClone_artefacts/Release/AU/Poly Evolver.component` → copiar a `~/Library/Audio/Plug-Ins/Components/`
- `build/PolyEvolverClone_artefacts/Release/VST3/Poly Evolver.vst3` → copiar a `~/Library/Audio/Plug-Ins/VST3/`
- `build/PolyEvolverClone_artefacts/Release/Standalone/Poly Evolver.app`

### Windows (VST3 + Standalone — Visual Studio 2022)
```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
```
Copiar `build\PolyEvolverClone_artefacts\Release\VST3\Poly Evolver.vst3` a `C:\Program Files\Common Files\VST3\`.

### Linux (VST3 + Standalone)
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/PolyEvolverDSPTests
```
Copiar `build/PolyEvolverClone_artefacts/Release/VST3/Poly Evolver.vst3` a `~/.vst3/`.
