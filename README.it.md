<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · **IT** · [日本語](README.ja.md) · [FR](README.fr.md) · [中文](README.zh.md)
<!-- TRANSLATIONS:END -->

# GEMC

<table>
  <thead>
    <tr>
      <th width="33%">Qualità</th>
      <th width="34%">Distribuzione</th>
      <th width="33%">Documentazione</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td align="center" valign="top">
        <a href="https://github.com/gemc/src/actions/workflows/test.yml">
          <img alt="Test" src="https://github.com/gemc/src/actions/workflows/test.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/sanitize.yml">
          <img alt="Sanitize" src="https://github.com/gemc/src/actions/workflows/sanitize.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/codeql.yml">
          <img alt="CodeQL" src="https://github.com/gemc/src/actions/workflows/codeql.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/thread_scaling.yml">
          <img alt="Thread Scaling"
               src="https://github.com/gemc/src/actions/workflows/thread_scaling.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/valgrind_profile.yml">
          <img alt="Valgrind Profile"
               src="https://github.com/gemc/src/actions/workflows/valgrind_profile.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/pygemc/actions/workflows/pygemc_tests.yml">
          <img alt="pygemc tests"
               src="https://github.com/gemc/pygemc/actions/workflows/pygemc_tests.yml/badge.svg">
        </a><br/>
        <a href="https://hub.docker.com/r/gemc/gemc">
          <img alt="Docker Pulls" src="https://img.shields.io/docker/pulls/gemc/gemc.svg">
        </a>
      </td>
      <td align="center" valign="top">
        <a href="https://github.com/gemc/src/actions/workflows/deploy.yml">
          <img alt="Deploy" src="https://github.com/gemc/src/actions/workflows/deploy.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/binary_tarballs.yml">
          <img alt="Binary Tarballs"
               src="https://github.com/gemc/src/actions/workflows/binary_tarballs.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/release_tarballs.yml">
          <img alt="Release Tarballs"
               src="https://github.com/gemc/src/actions/workflows/release_tarballs.yml/badge.svg?event=release">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/macos_tarball.yml">
          <img alt="macOS Tarball"
               src="https://github.com/gemc/src/actions/workflows/macos_tarball.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/dev_release.yml">
          <img alt="Nightly gemc Release"
               src="https://github.com/gemc/src/actions/workflows/dev_release.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/pygemc/actions/workflows/publish_pypi.yml">
          <img alt="Publish PyPI"
               src="https://github.com/gemc/pygemc/actions/workflows/publish_pypi.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/pygemc/actions/workflows/dev_release.yml">
          <img alt="Nightly pygemc Release"
               src="https://github.com/gemc/pygemc/actions/workflows/dev_release.yml/badge.svg">
        </a><br/>
        <a href="https://pypi.org/project/pygemc/">
          <img alt="pygemc PyPI" src="https://img.shields.io/pypi/v/pygemc.svg?cacheSeconds=300">
        </a>
      </td>
      <td align="center" valign="top">
        <a href="https://gemc.github.io/home/">
          <img alt="GEMC documentation" src="https://img.shields.io/badge/docs-gemc.github.io-blue.svg">
        </a><br/>
        <a href="https://github.com/gemc/src/actions/workflows/doxygen.yml">
          <img alt="Doxygen" src="https://github.com/gemc/src/actions/workflows/doxygen.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/home/actions/workflows/jekyll.yml">
          <img alt="Homepage" src="https://github.com/gemc/home/actions/workflows/jekyll.yml/badge.svg">
        </a><br/>
        <a href="https://github.com/gemc/binder-tutorials/actions/workflows/publish-image.yml">
          <img alt="Publish Jupyter Image"
               src="https://github.com/gemc/binder-tutorials/actions/workflows/publish-image.yml/badge.svg">
        </a>
      </td>
    </tr>
  </tbody>
</table>

**GEMC** è un'applicazione [Geant4](https://geant4.web.cern.ch) basata su database per simulazioni di
rivelatori e di trasporto delle radiazioni. La sua API Python consente di definire configurazioni complesse di
rivelatori senza scrivere codice Geant4.

Le descrizioni dei rivelatori restano separate dall'eseguibile: si creano in Python, si memorizzano in
database ASCII o SQLite e GEMC le carica a tempo di esecuzione per eseguire la simulazione Geant4.

I plugin C++ supportano risposte personalizzate dei rivelatori, campi magnetici, generatori di eventi e formati
di output.

![Architettura di GEMC](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

<br/>

## In evidenza

- Definizione dei rivelatori principalmente in Python
- Anteprima della geometria ed esportazione VTK con [`pyvista`](https://pyvista.org)
- Database ASCII e SQLite
- Importazione di geometrie da file GDML e CAD
- Visualizzazione interattiva Geant4/Qt e generazione di immagini fuori schermo
- Tipi di rivelatori sensibili integrati: `flux`, `gPhotonDetector`, `dosimeter`, `particle_counter`
- Output della simulazione in ASCII, CSV, JSON e [ROOT](https://root.cern)
- Generazione di eventi dalla GUI, dalla riga di comando, da file YAML e LUND
- Supporto per campi magnetici, inclusi campi multipolari e mappe ASCII
- Un modulo Python `analyzer` per leggere l'output della simulazione e produrre grafici (CSV, ROOT)
- Varianti della geometria e configurazioni dipendenti dal numero di run
- Compilazione C++ basata su meson con immagini Docker testate in CI per Linux `amd64` e `arm64`


<br/>

## Avvio rapido

Il modo più veloce per provare GEMC è attraverso gli esempi:

- [Avvio rapido Jupyter](https://mybinder.org/v2/gh/gemc/binder-tutorials/main?urlpath=lab/tree/notebooks/basic/quickstart.ipynb)
- [Documentazione ed esempi](https://gemc.github.io/home/)
- [Galleria degli esempi](https://gemc.github.io/home/examples/)

Un flusso di lavoro locale minimo che crea un rivelatore `counter` e simula 1000 eventi al suo interno:

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

Il comando di creazione del modello genera un sistema `counter`,
lo script Python costruisce la geometria e la memorizza in un file SQLite `gemc.db`,
`gemc` esegue la simulazione e `gemc-analyzer` produce un grafico di una variabile dall'output CSV.

<br/>

## Installazione

Per le istruzioni di installazione consulta la [guida all'installazione](https://gemc.github.io/home/installation/)

L'ambiente Python usa Python 3.10-3.14 e include `pymeshlab`. In arrivo nella prossima release:
il sottoprogetto pygemc seleziona un interprete Python installato e supportato e gestisce entrambi gli ambienti,
inclusa l'installazione delle dipendenze durante `meson install`.


<br/>

## pygemc

I sistemi dei rivelatori vengono costruiti e scritti nei database tramite
[`pygemc`](https://pypi.org/project/pygemc/). Un esempio di definizione di un volume sensibile a forma di
parallelepipedo per la misura del flusso:

```python
from pygemc import GVolume, autogeometry

cfg = autogeometry("examples", "counter")

flux = GVolume("flux_box")
flux.description = "air flux box"
flux.make_box(40.0, 40.0, 2.0)
flux.set_position(0, 0, 100)
flux.material = "G4_AIR"
flux.color = "3399FF"
flux.digitization = "flux"
flux.set_identifier("box", 2)
flux.publish(cfg)
```

Gli script di geometria possono scrivere database SQLite o ASCII, visualizzare la geometria con PyVista o
esportare file VTK.js:

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### Visualizzazione con PyVista

PyVista fa parte del normale flusso di lavoro di GEMC per la geometria. Consente agli utenti di ispezionare la
geometria del rivelatore prima di eseguire Geant4, esportare scene VTK.js portabili per la documentazione e
individuare errori di posizionamento o rotazione mentre modificano gli script di geometria in Python. Alcuni esempi:
<table>
  <tr>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/b2/b2.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/b2/gemc_view.png"
             alt="B2 PyVista" width="180"><br>
        Geant4 basic/b2
      </a>
    </td>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/materials/material.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/materials/gemc_view.png"
             alt="Materials PyVista" width="180"><br>
        Materiali
      </a>
    </td>
  </tr>
  <tr>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/scintillator_barrel/scintillator_barrel.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/scintillator_barrel/gemc_view.png"
             alt="Scintillator Barrel PyVista" width="180"><br>
        Rivelatore cilindrico a scintillatori
      </a>
    </td>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/dc/dc.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/dc/gemc_view.png"
             alt="Materials PyVista" width="180"><br>
        CLAS12 DC
      </a>
    </td>
  </tr>
  <tr>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/boolean_solids/boolean_solids.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/boolean_solids/gemc_view.png"
             alt="Boolean Solids PyVista" width="180"><br>
        Solidi booleani
      </a>
    </td>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/cad/cad.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/cad/gemc_view.png"
             alt="CAD Import PyVista" width="180"><br>
        Importazione CAD
      </a>
    </td>
  </tr>
</table>

Apri le scene interattive PyVista collegate, generate dagli esempi di GEMC.


<br/>

## Esecuzione delle simulazioni

GEMC si configura con file YAML e opzioni equivalenti da riga di comando. Un file di configurazione compatto può
definire il numero di run, il numero di eventi, il generatore, i sistemi di geometria, gli streamer di output e
il volume mondo:

```yaml
runno: 1
n: 100
nthreads: 1

gparticle:
  - name: proton
    p: 1500
    vz: -5.0

gsystem:
  - name: counter
    factory: sqlite

gstreamer:
  - filename: counter
    format: csv
  - filename: counter
    format: root

root: G4Box, 15*cm, 15*cm, 15*cm, G4_AIR
```

Esecuzione in modalità batch:

```shell
gemc counter.yaml
```

Esecuzione con la GUI Geant4:

```shell
gemc counter.yaml -gui
```

Esecuzione di un file di testo contenente una macro Geant4 (in arrivo nella prossima release):

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

L'impostazione YAML equivalente è `geant4_macro: run.mac`. GEMC esegue la macro dopo l'inizializzazione e la
configurazione della visualizzazione, prima di avviare la GUI o il terminale interattivo. I percorsi relativi
sono risolti rispetto alla directory di lavoro; Geant4 gestisce commenti, alias e comandi `/control/execute`
annidati. File mancanti e comandi non riusciti producono un codice di uscita diverso da zero.

In modalità batch, la macro controlla la generazione degli eventi con comandi come `/run/beamOn 100`; GEMC non
esegue poi automaticamente gli eventi specificati da `-n` o la ripartizione degli eventi di `-run_weights`.
Le condizioni del rivelatore vengono preparate con `-run`. Una macro di sola visualizzazione non genera eventi
a meno che non contenga un comando di avvio del fascio. Senza `geant4_macro`, la normale elaborazione degli
eventi resta invariata.

Generazione di un'immagine Geant4 fuori schermo:

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## Output e analisi

Il livello di output è basato su plugin. I formati degli streamer integrati includono:

| Formato | Note |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | Output testuale leggibile |
| `csv`   | Tabelle CSV per ciascun thread: hit digitalizzati, dati di verità, particelle generate e particelle generate tracciate |
| `json`  | Output strutturato degli eventi |
| `root`  | TTree di ROOT, disponibili quando GEMC è compilato con ROOT |

In arrivo nella prossima release: i dati dei run di uno stesso job GEMC vengono aggiunti per impostazione
predefinita agli stessi file di output. Abilita `-runs_to_separate_files=true` per salvare ciascun run di
condizioni in file propri, ad esempio `out_run18305_t0.json` e `out_run18306_t0.json`. Il suffisso `_t0`
continua a identificare il worker; l'output integrato dei run non ha il suffisso del worker. Tornando a un run
precedente, i dati già presenti per quel run vengono preservati. I file vengono finalizzati all'uscita del job.
I file delle precedenti invocazioni di GEMC vengono sostituiti.

I record degli eventi includono il run delle condizioni come `run` in JSON e CSV, `runNumber` nelle intestazioni
ROOT e negli alberi dei rivelatori e `run` nelle intestazioni ASCII. Usa questo campo per selezionare un run
delle condizioni nei file combinati. I numeri di evento locali possono ripetersi quando lo stesso run viene
elaborato di nuovo. L'opzione si applica agli output ordinari di eventi/run; la denominazione dei file SRO è
gestita dalla relativa implementazione.

In arrivo nella prossima release: è possibile abilitare la provenienza delle tracce nell'output degli eventi:

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` valorizza `otid` in ogni hit dei dati di verità. `-save_all_ancestors` abilita anche gli
ID delle tracce originali e scrive un banco `ancestors` senza duplicati, contenente ogni traccia che produce
hit e la sua intera catena di tracce madri. L'output CSV usa un file `_ancestors.csv` separato; ASCII, JSON e ROOT
includono il banco nel proprio output degli eventi.


`pygemc` fornisce alcune utilità per analizzare l'output CSV o ROOT. Per esempio:

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


Per esempio, dopo aver eseguito l'[esempio `b2`](https://gemc.github.io/home/examples/basic/b2/) con
`gemc b2.yaml -n=1000`, l'analizzatore produce:

<table>
  <tr>
    <td align="center">
      <img src="https://gemc.github.io/home/assets/images/examples/b2/analyzer_totEdep.png" width="100%"/>
      <br/>
      <sub><code>gemc-analyzer b2_t0_digitized.csv totEdep --kind csv</code></sub>
    </td>
    <td align="center">
      <img src="https://gemc.github.io/home/assets/images/examples/b2/analyzer_true_energy.png" width="100%"/>
      <br/>
      <sub><code>gemc-analyzer b2_t0_true_info.csv E --kind csv --data true_info</code></sub>
    </td>
  </tr>
</table>

<br/>

## Documentazione

- [Pagina principale di GEMC](https://gemc.github.io/home/)
- [Logging C++](https://gemc.github.io/home/documentation/api/logging/) — modelli di messaggio con parametri numerati,
  filtraggio e gestione degli errori; i metodi per i modelli sono in arrivo nella prossima release
- [Scalabilità dei thread](https://gemc.github.io/home/documentation/support/thread_scaling) — benchmark multithread
  e misurazioni della scalabilità al variare del numero di thread
- [Profilazione](https://gemc.github.io/home/documentation/support/valgrind_profile) — metriche di Valgrind callgrind
  e come leggerle
- [Repository dell'API Python](https://github.com/gemc/pygemc)
- [Repository dei sistemi GEMC di CLAS12](https://github.com/gemc/clas12-systems)


<br/>

## Contribuire

I contributi sono benvenuti tramite normali pull request. Prima di aprire una pull request, esegui i test meson
pertinenti e mantieni le modifiche mirate. Vedi:

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [Guida al flusso di lavoro CI](.github/workflows/README.md)

In arrivo nella prossima release: i metodi di logging C++ accettano messaggi completi con parametri numerati:

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

Migra le chiamate che concatenano stringhe nei plugin esterni e ricompila usando gli header GEMC corrispondenti.
I metodi transitori `*Template()` restano alias che inoltrano le chiamate. Consulta la
[guida al logging](https://gemc.github.io/home/documentation/api/logging/) per le regole dei segnaposto e la gestione
del testo diagnostico dinamico.

I cataloghi di logging in inglese sono generati dai template C++ nel repository che ne è responsabile. Consulta
i [cataloghi dei messaggi](translations/README.md) per i comandi di estrazione, validazione e installazione.
Il logging rileva automaticamente la lingua; `-language=it` seleziona l'italiano e `-language=en` forza l'inglese.
Quando manca una traduzione, viene usato l'inglese. Il flusso di lavoro condiviso Claude/Codex genera i cataloghi
nelle lingue del progetto tramite lo stesso job cron eseguito nei giorni feriali per tradurre il sito web e i README.

In arrivo nella prossima release: i controlli della GUI, i tooltip, le descrizioni delle geometrie, i messaggi
dell'analizzatore e le etichette dei pulsanti SVG usano la stessa selezione della lingua. Consulta le
[traduzioni della GUI](translations/gui/README.md). Gli strumenti di Qt Linguist compilano i cataloghi della GUI
durante la compilazione; le traduzioni delle finestre di dialogo standard usano i dati linguistici installati di Qt.

<br/>

## Citazione

Se usi GEMC in un lavoro scientifico, cita:

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

BibTeX e altri formati di citazione sono in [`CITATION.md`](CITATION.md).

<br/>

## Licenza

GEMC è distribuito con la [licenza Apache, versione 2.0](LICENSE); consulta [`NOTICE`](NOTICE) per le attribuzioni e
i riconoscimenti relativi a terze parti. Il software dipende inoltre da componenti di terze parti con licenze
separate, tra cui Geant4, CLHEP, Qt, ROOT, SQLite e Assimp.

<br/>

## Roadmap

Consulta la [roadmap del progetto](https://github.com/orgs/gemc/projects/1/views/4) per i piani di sviluppo attuali.
