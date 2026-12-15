<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · [IT](README.it.md) · [日本語](README.ja.md) · **FR** · [中文](README.zh.md)
<!-- TRANSLATIONS:END -->

# GEMC

<table>
  <thead>
    <tr>
      <th width="33%">Qualité</th>
      <th width="34%">Déploiement</th>
      <th width="33%">Documentation</th>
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

**GEMC** est une application [Geant4](https://geant4.web.cern.ch) pilotée par des bases de données, destinée aux
simulations de détecteurs et de transport des rayonnements. Son API Python permet de définir des configurations
de détecteurs complexes sans écrire de code Geant4.

Les descriptions de détecteurs restent séparées de l'exécutable : vous les créez en Python, vous les stockez
dans des bases de données ASCII ou SQLite, et GEMC les charge à l'exécution pour lancer la simulation Geant4.

Des plugins C++ prennent en charge la réponse personnalisée des détecteurs, les champs magnétiques, les
générateurs d'événements et les formats de sortie.

![Architecture de GEMC](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

<br/>

## Points forts

- Définition des détecteurs centrée sur Python
- Aperçu de la géométrie et export VTK avec [`pyvista`](https://pyvista.org)
- Bases de données ASCII et SQLite
- Import de géométries depuis des fichiers GDML et CAO
- Visualisation interactive Geant4/Qt et génération d'images hors écran
- Types de détecteurs sensibles intégrés : `flux`, `gPhotonDetector`, `dosimeter`, `particle_counter`
- Sortie de simulation en ASCII, CSV, JSON et [ROOT](https://root.cern)
- Génération d'événements depuis l'interface graphique, la ligne de commande et les fichiers YAML et LUND
- Prise en charge des champs magnétiques, y compris les champs multipolaires et les cartes de champ ASCII
- Un module Python `analyzer` pour lire les sorties de simulation et en tracer les données (CSV, ROOT)
- Variantes de géométrie et configurations dépendant du numéro de run
- Compilation C++ avec meson et images Docker testées en intégration continue pour Linux `amd64` et `arm64`


<br/>

## Démarrage rapide

Le moyen le plus rapide d'essayer GEMC est de passer par les exemples :

- [Démarrage rapide Jupyter](https://mybinder.org/v2/gh/gemc/binder-tutorials/main?urlpath=lab/tree/notebooks/basic/quickstart.ipynb)
- [Documentation et exemples](https://gemc.github.io/home/)
- [Galerie d'exemples](https://gemc.github.io/home/examples/)

**À venir dans la prochaine version :** copiez un exemple installé dans votre répertoire courant avec
`gemc-example`, sans définir `GEMC_HOME` :

```shell
gemc-example --list
gemc-example basic/b1
cd b1
./b1.py
gemc b1.yaml -n=10
```

L'utilitaire est fourni avec GEMC, utilise les exemples de la même installation et refuse d'écraser une
destination existante. Il nécessite Python 3 ; l'exécution du script de géométrie nécessite également `pygemc`.

Une procédure locale minimale qui crée un détecteur `counter` et y simule le passage de 1000 événements :

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

La commande de création à partir d'un modèle crée un système `counter`,
le script Python construit la géométrie et l'enregistre dans un fichier SQLite `gemc.db`,
`gemc` lance la simulation, et `gemc-analyzer` trace une variable à partir de la sortie CSV.

<br/>

## Installation

Pour les instructions d'installation, consultez le [guide d'installation](https://gemc.github.io/home/installation/)

L'environnement Python utilise Python 3.10-3.15. À venir dans la prochaine version :
le sous-projet pygemc sélectionne une version de Python installée et prise en charge, et gère les deux
environnements, y compris l'installation des dépendances de base lors de `meson install`. La réparation des
maillages et les aperçus robustes d'opérations booléennes nécessitent le groupe de dépendances optionnel
`pygemc[mesh]` dans un environnement pris en charge par `pymeshlab`.


<br/>

## pygemc

Les systèmes de détecteurs sont construits et enregistrés dans des bases de données avec
[`pygemc`](https://pypi.org/project/pygemc/). Voici un exemple de définition d'une boîte sensible de type flux :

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

Les scripts de géométrie peuvent écrire des bases de données SQLite ou ASCII, afficher la géométrie avec
PyVista ou exporter des fichiers VTK.js :

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### Visualisation PyVista

PyVista fait partie du processus habituel de création des géométries dans GEMC. Il permet d'inspecter la
géométrie des détecteurs avant de lancer Geant4, d'exporter des scènes VTK.js portables pour la documentation
et de repérer les erreurs de placement ou de rotation lors de la modification des scripts de géométrie Python.
Quelques exemples :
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
        Matériaux
      </a>
    </td>
  </tr>
  <tr>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/scintillator_barrel/scintillator_barrel.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/scintillator_barrel/gemc_view.png"
             alt="Scintillator Barrel PyVista" width="180"><br>
        Tonneau de scintillateurs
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
        Solides booléens
      </a>
    </td>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/cad/cad.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/cad/gemc_view.png"
             alt="CAD Import PyVista" width="180"><br>
        Import CAO
      </a>
    </td>
  </tr>
</table>

Ouvrez les scènes PyVista interactives accessibles par ces liens, générées à partir des exemples GEMC.


<br/>

## Lancer des simulations

GEMC se configure à l'aide de fichiers YAML et d'options de ligne de commande équivalentes. Un fichier de
pilotage compact peut définir le numéro de run, le nombre d'événements, le générateur, les systèmes de
géométrie, les modules de sortie et le volume monde :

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

Lancez en mode batch :

```shell
gemc counter.yaml
```

Lancez avec l'interface graphique Geant4 :

```shell
gemc counter.yaml -gui
```

Exécutez un fichier texte de macro Geant4 (à venir dans la prochaine version) :

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

Le paramètre YAML équivalent est `geant4_macro: run.mac`. GEMC exécute la macro après l'initialisation et la
configuration de la visualisation, avant d'entrer dans l'interface graphique ou le terminal interactif. Les
chemins relatifs sont résolus à partir du répertoire de travail ; Geant4 gère les commentaires, les alias et
les commandes `/control/execute` imbriquées. Les fichiers manquants et les commandes en échec produisent un
code de sortie non nul.

En mode batch, la macro contrôle la génération d'événements à l'aide de commandes telles que
`/run/beamOn 100` ; GEMC ne traite ensuite automatiquement ni les événements demandés par `-n` ni ceux répartis
par `-run_weights`. Les conditions du détecteur sont préparées à l'aide de `-run`. Une macro de visualisation
seule ne génère aucun événement, sauf si elle contient une commande de lancement du faisceau. Sans
`geant4_macro`, le traitement habituel des événements reste inchangé.

Générez une image Geant4 hors écran :

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## Sortie et analyse

La couche de sortie repose sur des plugins. Les formats intégrés des modules de sortie incluent :

| Format  | Remarques                                                                                                        |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | Sortie texte lisible par l'humain                                                                                 |
| `csv`   | Tables CSV par thread pour les hits numérisés, les informations de vérité, les particules générées et les particules générées suivies |
| `json`  | Sortie d'événements structurée                                                                                    |
| `root`  | TTrees ROOT, disponibles lorsque GEMC est compilé avec ROOT                                                       |

À venir dans la prochaine version, les données des runs d'une même tâche GEMC sont ajoutées par défaut aux
mêmes fichiers de sortie. Activez `-runs_to_separate_files=true` pour placer chaque run de conditions dans
ses propres fichiers, par exemple `out_run18305_t0.json` et `out_run18306_t0.json`. Le suffixe `_t0` identifie
toujours le thread de travail ; la sortie intégrée du run n'a pas de suffixe de thread de travail. Le retour
à un run antérieur préserve les données existantes de ce run. Les fichiers sont finalisés à la fin de la
tâche. Les fichiers des exécutions précédentes de GEMC sont remplacés.

Les enregistrements d'événements incluent le run de conditions sous le nom `run` en JSON et CSV, `runNumber`
dans les en-têtes ROOT et les arbres de détecteurs, et `run` dans les en-têtes ASCII. Utilisez ce champ pour
sélectionner un run de conditions dans les fichiers combinés. Les numéros d'événements locaux peuvent se
répéter lorsque le même run est traité à nouveau. L'option s'applique aux sorties ordinaires d'événements et
de runs ; le nommage SRO relève de sa propre implémentation.

À venir dans la prochaine version, la provenance des trajectoires peut être activée pour la sortie d'événements :

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` renseigne `otid` dans chaque hit contenant les informations de vérité.
`-save_all_ancestors` active également les identifiants des trajectoires d'origine et écrit une banque
`ancestors` dédupliquée contenant chaque trajectoire produisant un hit et sa chaîne complète de trajectoires
parentes. La sortie CSV utilise un fichier `_ancestors.csv` distinct ; les formats ASCII, JSON et ROOT
incluent la banque dans leur sortie d'événements.


`pygemc` fournit quelques utilitaires pour analyser les sorties CSV ou ROOT. Par exemple :

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


Par exemple, après avoir exécuté l'[exemple `b2`](https://gemc.github.io/home/examples/basic/b2/) avec
`gemc b2.yaml -n=1000`, l'analyseur produit :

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

## Documentation

- [Page d'accueil de GEMC](https://gemc.github.io/home/)
- [Journalisation C++](https://gemc.github.io/home/documentation/api/logging/) — modèles de messages numérotés,
  filtrage et gestion des erreurs ; les méthodes utilisant des modèles sont à venir dans la prochaine version
- [Passage à l'échelle des threads](https://gemc.github.io/home/documentation/support/thread_scaling) — tests
  de performance multithread et mesure du passage à l'échelle en faisant varier le nombre de threads
- [Profilage](https://gemc.github.io/home/documentation/support/valgrind_profile) — métriques callgrind de
  Valgrind et leur interprétation
- [Dépôt de l'API Python](https://github.com/gemc/pygemc)
- [Dépôt des systèmes CLAS12 pour GEMC](https://github.com/gemc/clas12-systems)


<br/>

## Contribuer

Les contributions sont les bienvenues via les pull requests habituelles. Avant d'ouvrir une pull request,
exécutez les tests meson pertinents et gardez vos modifications ciblées. Voir :

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [Guide des workflows CI](.github/workflows/README.md)

À venir dans la prochaine version : les méthodes de journalisation C++ acceptent des messages complets avec
des paramètres numérotés :

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

Migrez les appels utilisant la concaténation dans les plugins externes et recompilez avec les en-têtes GEMC
correspondants. Les méthodes transitoires `*Template()` restent des alias de redirection. Consultez le
[guide de journalisation](https://gemc.github.io/home/documentation/api/logging/) pour les règles des
espaces réservés et la gestion du texte de diagnostic dynamique.

Les catalogues de journalisation en anglais sont générés à partir des modèles C++ dans les dépôts qui les
contiennent. Consultez [les catalogues de messages](translations/README.md) pour les commandes d'extraction,
de validation et d'installation. La journalisation détecte automatiquement la langue ; `-language=it`
sélectionne l'italien et `-language=en` force l'anglais. En l'absence de traduction, l'anglais est utilisé.
Le workflow Claude/Codex partagé génère les catalogues dans les langues du projet via la même tâche cron
exécutée les jours de semaine pour les traductions du site web et des README.

À venir dans la prochaine version : les commandes de l'interface graphique, les infobulles, les descriptions
de géométrie, les messages de l'analyseur et les libellés des boutons SVG utilisent la même sélection de
langue. Consultez [les traductions de l'interface graphique](translations/gui/README.md). Les outils
Qt Linguist compilent les catalogues de l'interface graphique pendant la compilation ; les traductions des
boîtes de dialogue standard utilisent les données linguistiques installées de Qt.

<br/>

## Citation

Si vous utilisez GEMC dans un travail scientifique, citez :

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

Le format BibTeX et d'autres formats de citation sont disponibles dans [`CITATION.md`](CITATION.md).

<br/>

## Licence

GEMC est distribué sous la [licence Apache, version 2.0](LICENSE) ; consultez [`NOTICE`](NOTICE) pour les
mentions d'attribution et les remerciements aux tiers. Le logiciel dépend également de composants tiers sous
licences distinctes, notamment Geant4, CLHEP, Qt, ROOT, SQLite et Assimp.

<br/>

## Feuille de route

Consultez la [feuille de route du projet](https://github.com/orgs/gemc/projects/1/views/4) pour les plans de
développement actuels.
