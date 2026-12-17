<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · [IT](README.it.md) · [日本語](README.ja.md) · **FR** · [中文](README.zh.md)
<!-- TRANSLATIONS:END -->

# GEMC

**GEMC** vous aide à utiliser [Geant4](https://geant4.web.cern.ch) pour étudier les interactions des particules
avec la matière. Vous pouvez commencer par vous demander quelle quantité d'énergie une particule dépose dans un
détecteur ou combien de particules atteignent un capteur situé derrière une cible. Aucune expérience préalable
de Geant4 ou du C++ n'est nécessaire pour débuter.

Décrivez votre dispositif en Python ou importez des maillages CAO, choisissez une source de particules et précisez
ce que vous souhaitez enregistrer. GEMC exécute la simulation. Vous pouvez ensuite changer un matériau ou déplacer
le détecteur et comparer les résultats.

## Démarrage rapide

Essayez les [notebooks interactifs](https://gemc.github.io/home/#try-gemc-in-your-browser) sans rien installer,
ou réalisez votre [première simulation](https://gemc.github.io/home/documentation/quickstart/) sur votre
ordinateur. La [galerie d'exemples](https://gemc.github.io/home/examples/) comprend des modèles de détecteurs,
des calculs de dose de rayonnement et des études optiques.

Une fois GEMC et ses outils Python installés, envoyez 1 000 protons vers une cible et tracez la distribution de
l'énergie déposée dans le détecteur situé derrière celle-ci.

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

Le modèle crée une configuration fonctionnelle du détecteur et du faisceau. Le script Python enregistre la
géométrie dans `gemc.db`. Après la simulation, `gemc-analyzer` trace la distribution de l'énergie déposée à chaque
impact.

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
destination existante. Il nécessite Python 3. L'exécution du script de géométrie requiert également `pygemc`.

<br/>

## Installation

Pour installer GEMC, consultez le [guide d'installation](https://gemc.github.io/home/installation/).

L'environnement Python utilise les versions 3.10 à 3.15 de Python. À partir de la prochaine version,
le sous-projet pygemc sélectionnera une version de Python prise en charge parmi celles qui sont installées et
gérera les deux environnements, y compris l'installation des dépendances principales lors de l'exécution de
`meson install`. La réparation des maillages et la prévisualisation robuste des opérations booléennes nécessitent
les dépendances facultatives de `pygemc[mesh]` dans un environnement pris en charge par `pymeshlab`.


<br/>

## pygemc

Utilisez [`pygemc`](https://pypi.org/project/pygemc/) pour décrire un détecteur et choisir les données à
enregistrer. Voici comment ajouter un volume d'air qui enregistre les passages de particules.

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

Les scripts de géométrie peuvent écrire des bases de données SQLite ou ASCII, afficher la géométrie avec PyVista
ou exporter des fichiers VTK.js :

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### Visualisation avec PyVista

PyVista fait partie des outils couramment utilisés pour la modélisation géométrique dans GEMC. Il permet
d'inspecter la géométrie du détecteur avant d'exécuter Geant4, d'exporter des scènes VTK.js portables pour la
documentation et de repérer les erreurs de positionnement ou de rotation lors de la modification des scripts de
géométrie en Python. Quelques exemples :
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
        Importation CAO
      </a>
    </td>
  </tr>
</table>

Cliquez sur les liens pour ouvrir les scènes PyVista interactives générées à partir des exemples GEMC.


<br/>

## Exécution de simulations

GEMC se configure à l'aide de fichiers YAML et d'options équivalentes en ligne de commande. Un fichier de
pilotage compact peut définir le numéro de run, le nombre d'événements, le générateur, les systèmes géométriques,
les modules de gestion des flux de sortie et le volume monde :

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

Exécution en mode batch :

```shell
gemc counter.yaml
```

Exécution avec l'interface graphique de Geant4 :

```shell
gemc counter.yaml -gui
```

Exécution d'une macro Geant4 à partir d'un fichier texte (à venir dans la prochaine version) :

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

Le paramètre YAML équivalent est `geant4_macro: run.mac`. GEMC exécute la macro après l'initialisation et la
configuration de la visualisation, avant d'ouvrir l'interface graphique ou le terminal interactif. Les chemins
relatifs sont résolus à partir du répertoire de travail. Geant4 gère les commentaires, les alias et les commandes
`/control/execute` imbriquées. Un fichier manquant ou l'échec d'une commande entraîne un code de sortie non nul.

En mode batch, la macro contrôle la génération d'événements à l'aide de commandes telles que `/run/beamOn 100`.
GEMC ne génère ensuite automatiquement ni les événements spécifiés par `-n` ni ceux répartis selon `-run_weights`.
Les conditions du détecteur sont préparées à l'aide de `-run`. Une macro destinée uniquement à la visualisation
ne génère aucun événement, sauf si elle contient une commande de mise en marche du faisceau. Sans
`geant4_macro`, le traitement habituel des événements reste inchangé.

Génération d'une image Geant4 hors écran :

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## Sortie et analyse

La couche de sortie repose sur des plugins. Les formats de flux de sortie intégrés comprennent :

| Format  | Remarques                                                                                                        |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | Sortie en texte clair                                                                                            |
| `csv`   | Tables CSV par thread pour les impacts numérisés, les données de vérité, les particules générées et les particules générées ayant fait l'objet d'un suivi |
| `json`  | Sortie structurée des événements                                                                                 |
| `root`  | Arbres TTree de ROOT, disponibles lorsque GEMC est compilé avec ROOT                                              |

À partir de la prochaine version, les données des différents runs d'une même tâche GEMC seront ajoutées par
défaut aux mêmes fichiers de sortie. Activez `-runs_to_separate_files=true` pour enregistrer chaque run
correspondant à un jeu de conditions dans des fichiers distincts, par exemple `out_run18305_t0.json` et
`out_run18306_t0.json`. Le suffixe `_t0` identifie toujours le thread de travail. La sortie intégrée du run ne
comporte aucun suffixe de thread. Lorsque vous revenez à un run antérieur, les données déjà enregistrées pour ce
run sont conservées. Les fichiers sont finalisés à la fin de la tâche. Les fichiers issus d'exécutions
antérieures de GEMC sont remplacés.

Les enregistrements d'événements contiennent le numéro du run qui définit les conditions, sous le nom `run` en
JSON et en CSV, `runNumber` dans les en-têtes et les arbres de détecteurs ROOT, et `run` dans les en-têtes ASCII.
Utilisez ce champ pour sélectionner le run correspondant aux conditions voulues dans les fichiers combinés.
Les numéros d'événements locaux peuvent se répéter lorsqu'un même run est traité à nouveau. Cette option
s'applique aux sorties ordinaires par événement et par run. L'implémentation de SRO définit ses propres
conventions de nommage.

Dans la prochaine version, vous pourrez activer l'enregistrement de la provenance des traces dans les données
de sortie des événements :

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` renseigne le champ `otid` dans les données de vérité de chaque impact.
`-save_all_ancestors` active également l'enregistrement des identifiants des traces d'origine et écrit une banque
`ancestors` sans doublons contenant chaque trace ayant produit un impact ainsi que toute sa chaîne d'ascendance.
La sortie CSV utilise un fichier `_ancestors.csv` distinct. Les formats ASCII, JSON et ROOT incluent cette banque
dans les données de sortie des événements.


Utilisez `gemc-analyzer` pour tracer une grandeur à partir d'un fichier CSV ou ROOT.

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


Par exemple, après l'exécution de l'[exemple `b2`](https://gemc.github.io/home/examples/basic/b2) avec
`gemc b2.yaml -n=1000`, l'analyseur produit les graphiques suivants :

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
- [Journalisation en C++](https://gemc.github.io/home/documentation/api/logging/) — modèles de messages à
  paramètres numérotés, filtrage et gestion des erreurs. Les méthodes utilisant ces modèles seront disponibles
  dans la prochaine version
- [Performances selon le nombre de threads](https://gemc.github.io/home/documentation/support/thread_scaling) —
  tests de performance multithread et mesures sur une plage de nombres de threads
- [Profilage](https://gemc.github.io/home/documentation/support/valgrind_profile) — métriques de Callgrind
  dans Valgrind et interprétation des résultats
- [Dépôt de l'API Python](https://github.com/gemc/pygemc)
- [Dépôt des systèmes GEMC de CLAS12](https://github.com/gemc/clas12-systems)


<br/>

<a id="highlights"></a>

## Fonctionnement de GEMC

Votre géométrie et vos matériaux sont stockés dans des bases de données ASCII ou SQLite. GEMC les lit à
l'exécution, ce qui vous permet de modifier votre conception sans recompiler. Vous pouvez également importer une
géométrie GDML, prévisualiser un modèle avec PyVista et sélectionner une géométrie différente pour chaque run.

Choisissez un détecteur intégré pour enregistrer les traces, compter les particules, collecter les photons
optiques ou calculer la dose. Vous pouvez ajouter un plugin C++ pour personnaliser la réponse d'un détecteur,
un champ magnétique, un générateur d'événements ou un format de sortie.

Vous pouvez configurer un faisceau dans l'interface graphique, en ligne de commande ou avec YAML, ou lire des
événements à partir d'un fichier LUND. Pour les champs magnétiques, choisissez un multipôle ou chargez une carte
au format ASCII. Utilisez la visionneuse interactive Qt pour suivre les traces ou enregistrer des images hors
écran. Le projet utilise Meson et teste des images Docker pour Linux sur les architectures AMD64 et ARM64.

![Architecture de GEMC](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

## Contribuer

Les contributions sont les bienvenues sous forme de pull requests, selon la procédure habituelle. Avant d'ouvrir
une pull request, exécutez les tests Meson pertinents et veillez à ce que vos modifications restent ciblées.
Consultez les documents suivants :

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [Guide du flux de travail d'intégration continue](.github/workflows/README.md)

Dans la prochaine version, les méthodes de journalisation en C++ accepteront des messages complets avec des
paramètres numérotés :

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

Dans les plugins externes, adaptez les appels qui utilisent la concaténation et recompilez les plugins avec les
en-têtes GEMC correspondants. Les méthodes transitoires `*Template()` restent des alias qui transmettent les
appels aux nouvelles méthodes. Consultez le
[guide de journalisation](https://gemc.github.io/home/documentation/api/logging/) pour connaître les règles
d'utilisation des marqueurs de substitution et savoir comment gérer les messages de diagnostic dynamiques.

Les catalogues de messages de journalisation en anglais sont générés à partir des modèles C++ dans chaque dépôt
qui les définit. Consultez la documentation sur les [catalogues de messages](translations/README.md) pour
connaître les commandes d'extraction, de validation et d'installation. Le système de journalisation détecte
automatiquement la langue. L'option `-language=it` sélectionne l'italien et `-language=en` impose l'anglais.
En l'absence de traduction, le message s'affiche en anglais. Le flux de travail commun à Claude et Codex génère
les catalogues dans les langues du projet à l'aide de la même tâche cron que celle qui traduit le site web et
les README du lundi au vendredi.

Dans la prochaine version, le même choix de langue s'appliquera aux commandes de l'interface graphique, aux
info-bulles, aux descriptions de géométrie, aux messages de l'analyseur et aux libellés des boutons SVG.
Consultez les [traductions de l'interface graphique](translations/gui/README.md). Les outils Qt Linguist compilent
les catalogues de l'interface graphique lors de la compilation du logiciel. Les traductions des boîtes de dialogue
standard utilisent les données linguistiques installées avec Qt.

<br/>

## Citation

Si vous utilisez GEMC dans des travaux scientifiques, citez la référence suivante :

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

La référence au format BibTeX et dans d'autres formats de citation figure dans [`CITATION.md`](CITATION.md).

<br/>

## Licence

GEMC est distribué sous la [licence Apache, version 2.0](LICENSE). Consultez [`NOTICE`](NOTICE) pour les mentions
d'attribution et les remerciements aux tiers. Le logiciel dépend également de composants tiers régis par des
licences distinctes, notamment Geant4, CLHEP, Qt, ROOT, SQLite et Assimp.

<br/>

## Feuille de route

Consultez la [feuille de route du projet](https://github.com/orgs/gemc/projects/1/views/4) pour connaître les
développements actuellement prévus.

<details>
<summary>État des compilations, des tests et des paquets</summary>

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

</details>
