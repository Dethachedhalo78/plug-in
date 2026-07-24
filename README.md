# Recenter — plugin VST3 (JUCE)

Ricentra il bilanciamento stereo di un sample senza convertirlo in mono:
misura il livello medio (RMS, con costante di tempo lenta) di L e R e
applica un guadagno correttivo continuo così che l'energia media sia
sempre bilanciata al centro. La larghezza stereo resta intatta — corregge
solo il pan "incorporato" nel sample, per poter applicare il tuo pan
in modo assoluto sopra.

Parametri:
- **Strength** (0–100%): quanta correzione applicare
- **Speed** (20–5000 ms): quanto lentamente reagisce l'analisi. Per
  melodie/sample con un bias di panning statico, tienilo alto
  (1000–3000 ms) così non "insegue" un panning intenzionale del suono.
- **Bypass**

Non ho un compilatore Windows in questo ambiente, quindi il progetto va
compilato una volta (10 minuti) con uno dei due metodi qui sotto. Il
risultato è un vero file `Recenter.vst3` da copiare in
`C:\Program Files\Common Files\VST3`.

## Metodo 1 — Compilazione automatica in cloud (nessuna installazione)

1. Crea un repository GitHub gratuito e carica questa cartella
   (include già `.github/workflows/build-windows.yml`).
2. Vai su Actions → "Build VST3 (Windows)" → Run workflow.
3. Al termine (circa 5-8 minuti), scarica l'artifact
   "Recenter-VST3-Windows": contiene `Recenter.vst3` pronto.
4. Copia la cartella `Recenter.vst3` in
   `C:\Program Files\Common Files\VST3`.

## Metodo 2 — Compilazione locale su Windows

Requisiti (tutti gratuiti):
- Visual Studio 2022 Community (workload "Desktop development with C++")
- CMake (incluso in Visual Studio, oppure da cmake.org)
- Connessione internet al primo build (CMake scarica JUCE da GitHub in automatico)

Passaggi (PowerShell o CMD, dentro la cartella del progetto):

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target Recenter_VST3
```

Il plugin compilato si trova in:
```
build\Recenter_artefacts\Release\VST3\Recenter.vst3
```

Copialo in `C:\Program Files\Common Files\VST3`, riavvia la DAW e
rifai la scansione dei plugin.

## Uso consigliato

Inseriscilo come primo plugin su ogni traccia melodica, prima di
qualsiasi pan/EQ/altro. Imposta Speed alto (es. 2000 ms) e Strength
al 100% per neutralizzare il pan incorporato nel sample; poi applica
il pan che vuoi tu a valle: sarà l'unico pan realmente udibile.
