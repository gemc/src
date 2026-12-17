<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · **IT** · [日本語](README.ja.md) · [FR](README.fr.md) · [中文](README.zh.md)
<!-- TRANSLATIONS:END -->

# GEMC

**GEMC** ti aiuta a usare [Geant4](https://geant4.web.cern.ch) per studiare come le particelle interagiscono
con la materia. Puoi iniziare chiedendoti, ad esempio, quanta energia deposita una particella in un rivelatore o
quante particelle raggiungono un sensore posto dietro un bersaglio. Per iniziare non occorre alcuna esperienza
pregressa con Geant4 o C++.

Descrivi la configurazione sperimentale in Python o importa mesh CAD, scegli una sorgente di particelle e
specifica cosa registrare. GEMC esegue la simulazione. Puoi poi cambiare un materiale o spostare il rivelatore
e confrontare i risultati.

## Avvio rapido

Prova i [notebook interattivi](https://gemc.github.io/home/#try-gemc-in-your-browser) senza installare nulla,
oppure segui la guida alla [prima simulazione](https://gemc.github.io/home/documentation/quickstart/) sul tuo
computer. La [galleria degli esempi](https://gemc.github.io/home/examples/) include modelli di rivelatori,
calcoli della dose di radiazioni e studi di ottica.

Una volta installati GEMC e i relativi strumenti Python, invia 1.000 protoni verso un bersaglio e rappresenta
graficamente l'energia depositata nel rivelatore posto dietro il bersaglio.

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

Il template crea una configurazione funzionante del rivelatore e del fascio. Lo script Python salva la geometria
in `gemc.db`. Al termine della simulazione, `gemc-analyzer` traccia il grafico dell'energia depositata in ciascun hit.

**In arrivo nella prossima versione:** copia un esempio installato nella directory corrente con
`gemc-example`, senza impostare `GEMC_HOME`:

```shell
gemc-example --list
gemc-example basic/b1
cd b1
./b1.py
gemc b1.yaml -n=10
```

Questo strumento è incluso in GEMC, usa gli esempi della stessa installazione e non sovrascrive una destinazione
esistente. Richiede Python 3. Per eseguire lo script che definisce la geometria occorre anche `pygemc`.

<br/>

## Installazione

Per le istruzioni di installazione consulta la
[guida all'installazione](https://gemc.github.io/home/installation/)

L'ambiente Python usa le versioni da 3.10 a 3.15 di Python. In arrivo nella prossima versione:
il sottoprogetto pygemc selezionerà una versione supportata di Python tra quelle installate e gestirà entrambi
gli ambienti, provvedendo anche a installare le dipendenze principali durante l'esecuzione di `meson install`.
La riparazione delle mesh e la generazione di anteprime affidabili delle operazioni booleane richiedono
l'extra opzionale `pygemc[mesh]` in un ambiente supportato da `pymeshlab`.


<br/>

## pygemc

Usa [`pygemc`](https://pypi.org/project/pygemc/) per descrivere un rivelatore e scegliere cosa registrare.
Ecco come aggiungere un volume d'aria che registra il passaggio delle particelle.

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

Gli script che definiscono la geometria possono scrivere database SQLite o ASCII, visualizzare la geometria
con PyVista o esportare file VTK.js:

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### Visualizzazione con PyVista

PyVista fa parte del normale flusso di lavoro per la gestione della geometria in GEMC. Permette di esaminare
la geometria del rivelatore prima di eseguire Geant4, esportare scene VTK.js portabili per la documentazione
e individuare errori di posizionamento o rotazione durante la modifica degli script Python che definiscono
la geometria. Alcuni esempi:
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

Usa i collegamenti per aprire le scene interattive di PyVista generate a partire dagli esempi di GEMC.


<br/>

## Esecuzione delle simulazioni

GEMC si configura tramite file YAML e opzioni equivalenti della riga di comando. Un breve file di configurazione
può definire il numero identificativo del run, il numero di eventi, il generatore, i sistemi geometrici,
gli streamer di output e il volume mondo:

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

Esecuzione con la GUI di Geant4:

```shell
gemc counter.yaml -gui
```

Esecuzione di una macro Geant4 da un file di testo (in arrivo nella prossima versione):

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

L'impostazione YAML equivalente è `geant4_macro: run.mac`. GEMC esegue la macro dopo l'inizializzazione e la
configurazione della visualizzazione, prima di avviare la GUI o il terminale interattivo. I percorsi relativi
fanno riferimento alla directory di lavoro. Geant4 gestisce commenti, alias e comandi `/control/execute` annidati.
Se un file manca o un comando non riesce, il codice di uscita è diverso da zero.

In modalità batch, la macro controlla la generazione degli eventi con comandi come `/run/beamOn 100`. Una volta
terminata la macro, GEMC non esegue automaticamente gli eventi specificati con `-n` né quelli ripartiti in base
a `-run_weights`. Le condizioni del rivelatore vengono predisposte in base a `-run`. Una macro di sola
visualizzazione non genera eventi a meno che non contenga un comando di attivazione del fascio. In assenza di
`geant4_macro`, la normale elaborazione degli eventi resta invariata.

Generazione di un'immagine Geant4 senza visualizzarla sullo schermo:

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## Output e analisi

Il sistema di output è basato su plugin. Gli streamer integrati supportano i seguenti formati:

| Formato | Note                                                                                                                        |
|---------|-----------------------------------------------------------------------------------------------------------------------------|
| `ascii` | Testo leggibile dall'utente                                                                                                 |
| `csv`   | Tabelle CSV per ciascun thread con hit digitalizzati, dati di verità Monte Carlo, particelle generate e particelle generate tracciate |
| `json`  | Dati degli eventi in formato strutturato                                                                                     |
| `root`  | TTree di ROOT, disponibili quando GEMC è compilato con il supporto per ROOT                                                   |

A partire dalla prossima versione, per impostazione predefinita i dati dei run di uno stesso job GEMC verranno
aggiunti in coda agli stessi file di output. Imposta `-runs_to_separate_files=true` per salvare in file separati
i dati di ciascun run che definisce le condizioni del rivelatore, ad esempio `out_run18305_t0.json` e
`out_run18306_t0.json`. Il suffisso `_t0` continuerà a identificare il thread di lavoro. L'output integrato
del run non avrà alcun suffisso relativo al thread. Se si torna a un run precedente, i dati già registrati per
quel run vengono conservati. I file vengono finalizzati al termine del job. I file prodotti da precedenti
esecuzioni di GEMC vengono sovrascritti.

I record degli eventi riportano il numero del run che definisce le condizioni del rivelatore nel campo `run`
in JSON e CSV, `runNumber` nelle intestazioni e negli alberi dei rivelatori in ROOT e `run` nelle intestazioni
ASCII. Usa questo campo per selezionare il run di interesse nei file combinati. I numeri locali degli eventi
possono ripetersi quando lo stesso run viene elaborato nuovamente. L'opzione si applica ai normali file di
output degli eventi e dei run. Per SRO, l'assegnazione dei nomi ai file è gestita dalla relativa implementazione.

Nella prossima versione sarà possibile includere nell'output degli eventi le informazioni sull'origine delle tracce:

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` valorizza il campo `otid` di ciascun hit nei dati di verità Monte Carlo.
`-save_all_ancestors` abilita anche il salvataggio degli identificativi delle tracce originarie e scrive una
banca dati `ancestors` priva di duplicati, contenente ogni traccia che ha prodotto un hit e l'intera catena
delle sue tracce progenitrici. L'output CSV usa un file `_ancestors.csv` separato. I formati ASCII, JSON e ROOT
includono la banca dati nell'output degli eventi.


Usa `gemc-analyzer` per rappresentare graficamente una grandezza letta da un file CSV o ROOT.

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


Ad esempio, dopo l'esecuzione dell'[esempio `b2`](https://gemc.github.io/home/examples/basic/b2) con
`gemc b2.yaml -n=1000`, l'analizzatore produce i seguenti grafici:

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
- [Logging in C++](https://gemc.github.io/home/documentation/api/logging/) — modelli di messaggio con parametri
  numerati, filtraggio e gestione degli errori. I metodi basati su modelli arriveranno nella prossima versione
- [Scalabilità dei thread](https://gemc.github.io/home/documentation/support/thread_scaling) — benchmark
  multithread e misurazione della scalabilità al variare del numero di thread
- [Profilazione](https://gemc.github.io/home/documentation/support/valgrind_profile) — metriche di Callgrind
  di Valgrind e relativa interpretazione
- [Repository dell'API Python](https://github.com/gemc/pygemc)
- [Repository dei sistemi GEMC per CLAS12](https://github.com/gemc/clas12-systems)


<br/>

<a id="highlights"></a>

## Come funziona GEMC

La geometria e i materiali sono memorizzati in database ASCII o SQLite. GEMC li legge in fase di esecuzione,
così puoi modificare un progetto senza ricompilare. Puoi anche importare geometrie in formato GDML,
visualizzare in anteprima un modello con PyVista e selezionare una geometria diversa per ogni run.

Scegli un rivelatore integrato per registrare tracce, contare particelle, raccogliere fotoni ottici o calcolare
la dose. Puoi aggiungere un plugin C++ per personalizzare la risposta del rivelatore, il campo magnetico,
il generatore di eventi o il formato di output.

Puoi configurare un fascio nella GUI, dalla riga di comando o tramite YAML, oppure leggere eventi da un file LUND.
Per i campi magnetici, scegli un multipolo o carica una mappa in formato ASCII. Usa il visualizzatore interattivo
Qt per seguire le tracce o salvare immagini senza visualizzarle sullo schermo. Il progetto usa Meson e sottopone
a test le immagini Docker per Linux sia su AMD64 sia su ARM64.

![Architettura di GEMC](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

## Come contribuire

I contributi tramite le consuete pull request sono benvenuti. Prima di aprire una pull request, esegui i test
Meson pertinenti e limita le modifiche all'obiettivo della richiesta. Consulta:

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [Guida al flusso di lavoro CI](.github/workflows/README.md)

Nella prossima versione i metodi di logging in C++ accetteranno messaggi completi con parametri numerati:

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

Nei plugin esterni, aggiorna le chiamate che concatenano stringhe e ricompila i plugin usando i file di
intestazione della versione corrispondente di GEMC. I metodi transitori `*Template()` restano disponibili come
alias che inoltrano le chiamate ai nuovi metodi. Consulta la
[guida al logging](https://gemc.github.io/home/documentation/api/logging/) per le regole sui segnaposto e la
gestione dei messaggi diagnostici dinamici.

I cataloghi in inglese dei messaggi di log vengono generati a partire dai modelli C++ nei rispettivi repository
di origine. Consulta la sezione sui [cataloghi dei messaggi](translations/README.md) per i comandi di estrazione,
validazione e installazione. Il sistema di logging rileva automaticamente la lingua. `-language=it` seleziona
l'italiano e `-language=en` impone l'uso dell'inglese. In assenza di una traduzione viene usato il testo inglese.
Il flusso di lavoro condiviso Claude/Codex genera i cataloghi nelle lingue del progetto tramite lo stesso job
cron eseguito dal lunedì al venerdì per le traduzioni del sito web e dei README.

Nella prossima versione i controlli della GUI, i suggerimenti a comparsa, le descrizioni della geometria,
i messaggi dell'analizzatore e le etichette dei pulsanti SVG useranno la stessa impostazione della lingua.
Consulta le [traduzioni della GUI](translations/gui/README.md). Gli strumenti di Qt Linguist compilano i cataloghi
della GUI durante la compilazione del progetto. Le traduzioni delle finestre di dialogo standard utilizzano
i dati linguistici installati con Qt.

<br/>

## Citazione

Se usi GEMC in un lavoro scientifico, cita:

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

La citazione in formato BibTeX e in altri formati è disponibile in [`CITATION.md`](CITATION.md).

<br/>

## Licenza

GEMC è distribuito con la [licenza Apache, versione 2.0](LICENSE). Consulta [`NOTICE`](NOTICE) per le
attribuzioni e i ringraziamenti a terze parti. Il software dipende anche da componenti di terze parti
soggetti a licenze separate, tra cui Geant4, CLHEP, Qt, ROOT, SQLite e Assimp.

<br/>

## Roadmap

Consulta la [roadmap del progetto](https://github.com/orgs/gemc/projects/1/views/4) per conoscere i piani
di sviluppo attuali.

<details>
<summary>Stato delle build, dei test e dei pacchetti</summary>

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

</details>
