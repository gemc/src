<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · [IT](README.it.md) · **日本語** · [FR](README.fr.md) · [中文](README.zh.md)
<!-- TRANSLATIONS:END -->

# GEMC

<table>
  <thead>
    <tr>
      <th width="33%">品質</th>
      <th width="34%">デプロイ</th>
      <th width="33%">ドキュメント</th>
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

**GEMC** は、検出器および放射線輸送シミュレーションのためのデータベース駆動型の
[Geant4](https://geant4.web.cern.ch) アプリケーションです。Python API により、Geant4 のコードを書くことなく
複雑な検出器構成を定義できます。

検出器の記述は実行ファイルから分離されています。Python で作成し、ASCII または SQLite のデータベースに保存
しておけば、GEMC は実行時にそれを読み込んで Geant4 シミュレーションを実行します。

C++ プラグインにより、カスタムの検出器応答、磁場、イベントジェネレータ、出力フォーマットを扱えます。

![GEMC のアーキテクチャ](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

<br/>

## 主な特徴

- Python を中心とした検出器定義
- [`pyvista`](https://pyvista.org) によるジオメトリのプレビューと VTK エクスポート
- ASCII および SQLite データベース
- GDML および CAD ファイルからのジオメトリインポート
- インタラクティブな Geant4/Qt 可視化とオフスクリーン画像生成
- 組み込みの有感検出器タイプ: `flux`、`gPhotonDetector`、`dosimeter`、`particle_counter`
- ASCII、CSV、JSON、[ROOT](https://root.cern) によるシミュレーション出力
- GUI、コマンドライン、YAML、LUND ファイルからのイベント生成
- 多重極磁場や ASCII マップを含む磁場サポート
- シミュレーション出力（CSV、ROOT）の読み込みとプロットを行う Python の `analyzer` モジュール
- ジオメトリのバリエーションおよびラン番号依存の設定
- Linux `amd64` および `arm64` 向けに CI でテストされた Docker イメージを備えた Meson ベースの C++ ビルド


<br/>

## クイックスタート

GEMC を試す最も手早い方法は、サンプルを使うことです。

- [Jupyter クイックスタート](https://mybinder.org/v2/gh/gemc/binder-tutorials/main?urlpath=lab/tree/notebooks/basic/quickstart.ipynb)
- [ドキュメントとサンプル](https://gemc.github.io/home/)
- [サンプルギャラリー](https://gemc.github.io/home/examples/)

**次回リリース予定:** `GEMC_HOME` を設定せずに、インストール済みのサンプルを現在のディレクトリに
`gemc-example` でコピーできます。

```shell
gemc-example --list
gemc-example basic/b1
cd b1
./b1.py
gemc b1.yaml -n=10
```

このヘルパーは GEMC に同梱されており、同じインストール内のサンプルを使用し、コピー先がすでに存在する場合は
上書きを拒否します。Python 3 が必要で、ジオメトリスクリプトの実行には `pygemc` も必要です。

`counter` 検出器を作成し、そこで 1000 イベントをシミュレーションする最小限のローカルワークフローは次のとおりです。

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

このテンプレートコマンドは `counter` システムを作成し、
Python スクリプトがジオメトリを構築して SQLite ファイル `gemc.db` に保存します。
`gemc` がシミュレーションを実行し、`gemc-analyzer` が CSV 出力から変数をプロットします。

<br/>

## インストール

インストール手順については[インストールガイド](https://gemc.github.io/home/installation/)を参照してください。

Python 環境は Python 3.10〜3.15 を使用します。次回リリース予定:
pygemc サブプロジェクトは、サポート対象のインストール済み Python を選択し、`meson install` 時のコア依存
パッケージのインストールを含めて両方の環境を管理します。メッシュ修復と堅牢なブーリアン演算のプレビューには、
`pymeshlab` がサポートする環境でオプションの追加依存パッケージ群 `pygemc[mesh]` が必要です。


<br/>

## pygemc

検出器システムは [`pygemc`](https://pypi.org/project/pygemc/) を使って構築し、データベースに書き込みます。
フラックスを検出する有感ボックスを定義する例を示します。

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

ジオメトリスクリプトでは、SQLite や ASCII のデータベースへの書き込み、PyVista によるジオメトリ表示、
VTK.js ファイルのエクスポートが可能です。

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### PyVista による可視化

PyVista は通常の GEMC ジオメトリワークフローの一部です。Geant4 を実行する前に検出器ジオメトリを確認し、
ドキュメント用にポータブルな VTK.js シーンをエクスポートし、Python ジオメトリスクリプトの編集中に配置や
回転のミスを見つけることができます。いくつかの例を示します。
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
        マテリアル
      </a>
    </td>
  </tr>
  <tr>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/scintillator_barrel/scintillator_barrel.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/scintillator_barrel/gemc_view.png"
             alt="Scintillator Barrel PyVista" width="180"><br>
        シンチレータバレル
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
        ブーリアンソリッド
      </a>
    </td>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/cad/cad.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/cad/gemc_view.png"
             alt="CAD Import PyVista" width="180"><br>
        CAD インポート
      </a>
    </td>
  </tr>
</table>

GEMC のサンプルから生成された、リンク先のインタラクティブな PyVista シーンを開いてみてください。


<br/>

## シミュレーションの実行

GEMC は YAML ファイルと、それに相当するコマンドラインオプションで設定します。コンパクトなステアリング
ファイルで、ラン番号、イベント数、ジェネレータ、ジオメトリシステム、出力ストリーマ、ワールドボリュームを
定義できます。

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

バッチモードで実行:

```shell
gemc counter.yaml
```

Geant4 GUI で実行:

```shell
gemc counter.yaml -gui
```

Geant4 マクロテキストファイルを実行（次回リリース予定）:

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

相当する YAML 設定は `geant4_macro: run.mac` です。GEMC は初期化と可視化のセットアップの後、GUI または
インタラクティブターミナルに入る前にマクロを実行します。相対パスは作業ディレクトリを基準とし、Geant4 が
コメント、エイリアス、ネストされた `/control/execute` コマンドを処理します。ファイルが見つからない場合や
コマンドが失敗した場合は、ゼロ以外の終了ステータスになります。

バッチモードでは、マクロが `/run/beamOn 100` などのコマンドでイベント生成を制御します。GEMC はその後に
`-n` で指定したイベント数や `-run_weights` によって割り当てられたイベント数を自動的には実行しません。
検出器条件は `-run` を使って準備します。可視化のみのマクロは、beam-on コマンドを含まない限りイベントを
生成しません。`geant4_macro` がない場合、通常のイベント処理は変わりません。

オフスクリーンの Geant4 画像を生成:

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## 出力と解析

出力層はプラグインベースです。組み込みのストリーマフォーマットには次のものがあります。

| フォーマット | 備考 |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | 人間が読めるテキスト出力 |
| `csv`   | デジタイズされたヒット、真値情報、生成粒子、追跡された生成粒子についてのスレッドごとの CSV テーブル |
| `json`  | 構造化されたイベント出力 |
| `root`  | ROOT TTree。GEMC が ROOT を有効にしてビルドされている場合に利用可能 |

次回リリースでは、1 つの GEMC ジョブ内の複数のランがデフォルトで同じ出力ファイルに追記される予定です。
`-runs_to_separate_files=true` を有効にすると、各条件ランをそれぞれ個別のファイルに出力します。たとえば
`out_run18305_t0.json` や `out_run18306_t0.json` のようになります。`_t0` サフィックスは引き続きワーカーを
識別します。統合されたラン出力にはワーカーサフィックスが付きません。以前のランに戻っても、そのランの既存データは
保持されます。ファイルはジョブの終了時に確定されます。以前の GEMC 実行によるファイルは置き換えられます。

イベントレコードには、条件ランが JSON と CSV では `run`、ROOT ヘッダーと検出器ツリーでは `runNumber`、
ASCII ヘッダーでは `run` として含まれます。複数のランをまとめたファイル内で条件ランを選択するには、このフィールドを
使用します。同じランが再度処理されると、ローカルイベント番号は重複することがあります。このオプションは通常の
イベント/ラン出力に適用されます。SRO の命名規則はその実装によって決まります。

次回リリースでは、イベント出力でトラックの来歴情報を有効にできるようになる予定です。

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` は、各真値情報ヒットに `otid` を設定します。`-save_all_ancestors` は、
元のトラック ID も有効にし、ヒットを生成した各トラックと、その親トラックをすべてたどった系列を含む、
重複を除去した `ancestors` バンクを書き出します。CSV 出力では別個の `_ancestors.csv` ファイルを使用します。
ASCII、JSON、ROOT ではそのバンクをイベント出力に含めます。


`pygemc` は、CSV または ROOT 出力を解析するためのいくつかのユーティリティを提供します。例:

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


たとえば、[`b2` サンプル](https://gemc.github.io/home/examples/basic/b2/)を `gemc b2.yaml -n=1000` で実行した
後、アナライザは次のような出力を生成します。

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

## ドキュメント

- [GEMC ホームページ](https://gemc.github.io/home/)
- [C++ ロギング](https://gemc.github.io/home/documentation/api/logging/) — 番号付きメッセージテンプレート、
  フィルタリング、エラー処理。テンプレートメソッドは次回リリース予定
- [スレッドスケーリング](https://gemc.github.io/home/documentation/support/thread_scaling) — マルチスレッド
  ベンチマークとスレッド数を変えたスケーリング測定
- [プロファイリング](https://gemc.github.io/home/documentation/support/valgrind_profile) — Valgrind callgrind
  メトリクスとその読み方
- [Python API リポジトリ](https://github.com/gemc/pygemc)
- [CLAS12 GEMC システムリポジトリ](https://github.com/gemc/clas12-systems)


<br/>

## コントリビュート

通常のプルリクエストによる貢献を歓迎します。プルリクエストを作成する前に、関連する Meson テストを実行し、
変更の範囲を目的に絞ってください。以下を参照してください。

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [CI ワークフローガイド](.github/workflows/README.md)

次回リリース予定: C++ ロギングメソッドは、番号付きパラメータを含む完全なメッセージを受け取ります。

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

外部プラグイン内で文字列を連結しているロギング呼び出しを移行し、対応する GEMC ヘッダーを使って再ビルドしてください。
移行用の `*Template()` メソッドは引き続き転送エイリアスとして残ります。プレースホルダのルールと動的な診断テキストの
扱いについては、[ロギングガイド](https://gemc.github.io/home/documentation/api/logging/)を参照してください。

英語のロギングカタログは、各コードの管理元リポジトリ内の C++ テンプレートから生成されます。抽出、検証、インストールの
コマンドについては[メッセージカタログ](translations/README.md)を参照してください。ロギングは言語を自動的に
検出します。`-language=it` はイタリア語を選択し、`-language=en` は英語を強制します。翻訳が存在しない場合は
英語にフォールバックします。共通の Claude/Codex ワークフローが、ウェブサイトおよび README の翻訳に使われる
のと同じ平日の cron ジョブを通じて、プロジェクトの対応言語のカタログを生成します。

次回リリース予定: GUI コントロール、ツールチップ、ジオメトリの説明、アナライザメッセージ、SVG ボタンの
キャプションが同じ言語選択を使用します。[GUI 翻訳](translations/gui/README.md)を参照してください。Qt Linguist
ツールがビルド中に GUI カタログをコンパイルします。標準ダイアログの翻訳には Qt のインストール済み言語データ
を使用します。

<br/>

## 引用

科学研究で GEMC を使用する場合は、次を引用してください。

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

BibTeX およびその他の引用形式は [`CITATION.md`](CITATION.md) にあります。

<br/>

## ライセンス

GEMC は [Apache License, Version 2.0](LICENSE) の下でライセンスされています。著作権等の帰属表示および第三者への
謝辞については [`NOTICE`](NOTICE) を参照してください。本ソフトウェアは、Geant4、CLHEP、Qt、ROOT、SQLite、Assimp
を含む、個別にライセンスされた第三者コンポーネントにも依存しています。

<br/>

## ロードマップ

現在の開発計画については[プロジェクトロードマップ](https://github.com/orgs/gemc/projects/1/views/4)を参照して
ください。
