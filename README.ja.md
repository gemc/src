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

**GEMC** は、検出器および放射線輸送シミュレーションのためのデータベース駆動型
[Geant4](https://geant4.web.cern.ch) アプリケーションです。Python API を使うと、Geant4 のコードを
書かずに複雑な検出器構成を定義できます。

検出器の記述は実行ファイルから分離されています。Python で作成し、ASCII または SQLite データベースに
保存すると、GEMC が実行時に読み込んで Geant4 シミュレーションを実行します。

C++ プラグインにより、独自の検出器応答、磁場、イベントジェネレーター、出力形式に対応できます。

![GEMC アーキテクチャ](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

<br/>

## 主な特長

- Python を中心とした検出器定義
- [`pyvista`](https://pyvista.org) によるジオメトリのプレビューと VTK エクスポート
- ASCII、SQLite データベース
- GDML および CAD ファイルからのジオメトリインポート
- インタラクティブな Geant4/Qt 可視化とオフスクリーン画像生成
- 組み込みの有感検出器タイプ: `flux`、`gPhotonDetector`、`dosimeter`、`particle_counter`
- ASCII、CSV、JSON、[ROOT](https://root.cern) 形式のシミュレーション出力
- GUI、コマンドライン、YAML および LUND ファイルによるイベント生成
- 多重極磁場や ASCII マップを含む磁場サポート
- シミュレーション出力（CSV、ROOT）を読み込んでプロットする Python の `analyzer` モジュール
- ジオメトリのバリエーションとラン番号に依存する設定
- meson による C++ ビルドと、Linux `amd64` および `arm64` 向けの CI でテスト済みの Docker イメージ


<br/>

## クイックスタート

GEMC を最も手早く試す方法は、サンプルを使うことです。

- [Jupyter クイックスタート](https://mybinder.org/v2/gh/gemc/binder-tutorials/main?urlpath=lab/tree/notebooks/basic/quickstart.ipynb)
- [ドキュメントとサンプル](https://gemc.github.io/home/)
- [サンプルギャラリー](https://gemc.github.io/home/examples/)

`counter` 検出器を作成し、その検出器で 1000 イベントを実行する最小限のローカルワークフローは次のとおりです。

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

テンプレートコマンドが `counter` システムを作成し、
Python スクリプトがジオメトリを構築して SQLite ファイル `gemc.db` に保存します。
`gemc` がシミュレーションを実行し、`gemc-analyzer` が CSV 出力内の変数をプロットします。

<br/>

## インストール

インストール手順については、[インストールガイド](https://gemc.github.io/home/installation/) を参照してください。

Python 環境は Python 3.10〜3.14 を使用し、`pymeshlab` を含みます。次回リリースでは、
pygemc サブプロジェクトがサポート対象のインストール済み Python を選択し、`meson install` 時の
依存関係のインストールを含めて、両方の環境を管理する予定です。


<br/>

## pygemc

検出器システムは [`pygemc`](https://pypi.org/project/pygemc/) を使って構築され、データベースに書き込まれます。
flux 型の有感ボックスを定義する例を示します。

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

ジオメトリスクリプトでは、SQLite または ASCII データベースへの書き込み、PyVista によるジオメトリ表示、
VTK.js ファイルのエクスポートが可能です。

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### PyVista による可視化

PyVista は通常の GEMC ジオメトリワークフローの一部です。Geant4 を実行する前に検出器ジオメトリを
確認したり、ドキュメント向けに持ち運び可能な VTK.js シーンをエクスポートしたり、Python ジオメトリスクリプトの
編集中に配置や回転のミスを検出したりできます。いくつかの例を示します。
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
        材料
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

リンクを開くと、GEMC のサンプルから生成されたインタラクティブな PyVista シーンを表示できます。


<br/>

## シミュレーションの実行

GEMC は YAML ファイルと、それに相当するコマンドラインオプションで設定します。簡潔なステアリングファイルで、
ラン番号、イベント数、ジェネレーター、ジオメトリシステム、出力ストリーマー、ワールドボリュームを定義できます。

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

Geant4 マクロのテキストファイルを実行（次回リリースで導入予定）:

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

これに相当する YAML 設定は `geant4_macro: run.mac` です。GEMC は初期化と可視化の設定の後、
GUI または対話型端末に移行する前にマクロを実行します。相対パスは作業ディレクトリを基準に解釈されます。
Geant4 がコメント、エイリアス、ネストされた `/control/execute` コマンドを処理します。
ファイルが存在しない場合やコマンドが失敗した場合は、ゼロ以外の終了ステータスを返します。

バッチモードでは、マクロが `/run/beamOn 100` などのコマンドでイベント生成を制御します。GEMC はその後に、
`-n` で指定されたイベントや `-run_weights` で割り当てられたイベントを自動実行しません。検出器条件は `-run` を
使って準備されます。可視化専用のマクロは、ビーム実行コマンドを含まない限りイベントを生成しません。
`geant4_macro` を指定しない場合、通常のイベント処理は変わりません。

Geant4 の画像をオフスクリーンで生成:

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## 出力と解析

出力レイヤーはプラグインベースです。組み込みのストリーマー形式には次のものがあります。

| 形式    | 備考                                                                                                             |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | 人間が読めるテキスト出力                                                                                           |
| `csv`   | デジタイズされたヒット、真値情報、生成粒子、追跡された生成粒子をスレッドごとに記録した CSV テーブル                 |
| `json`  | 構造化されたイベント出力                                                                                           |
| `root`  | ROOT の TTree。GEMC が ROOT を有効にしてビルドされている場合に利用可能                                               |

次回リリースでは、1 つの GEMC ジョブ内の各ランの出力が、デフォルトで同じファイルに追記される予定です。
`-runs_to_separate_files=true` を有効にすると、各条件ランの出力を個別のファイルに保存できます。たとえば、
`out_run18305_t0.json` と `out_run18306_t0.json` です。`_t0` 接尾辞は引き続きワーカーを識別します。
統合されたラン出力にはワーカーの接尾辞が付きません。以前のランに戻っても、そのランの既存データは保持されます。
ファイルはジョブの終了時に確定されます。以前の GEMC 実行で作成されたファイルは上書きされます。

イベントレコードには、条件ランが JSON と CSV では `run`、ROOT のヘッダーと検出器ツリーでは `runNumber`、
ASCII のヘッダーでは `run` として記録されます。結合されたファイルから条件ランを選択するには、このフィールドを
使用してください。同じランを再度処理すると、ラン内のイベント番号が重複することがあります。このオプションは通常の
イベント/ラン出力に適用されます。SRO の命名規則は、その実装で定められます。

次回リリースでは、イベント出力にトラックの来歴を記録できるようになる予定です。

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` は、各真値情報ヒットの `otid` に値を設定します。`-save_all_ancestors` は元のトラックの
ID も有効にし、ヒットを生成した各トラックと、その親をたどる完全な連鎖を含む、重複を除いた `ancestors` バンクを
書き込みます。CSV 出力では別の `_ancestors.csv` ファイルを使用します。ASCII、JSON、ROOT では、
イベント出力にこのバンクを含めます。


`pygemc` は CSV または ROOT 出力を解析するためのユーティリティを提供します。例を示します。

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


たとえば、[`b2` サンプル](https://gemc.github.io/home/examples/basic/b2/) を
`gemc b2.yaml -n=1000` で実行すると、アナライザーは次のような出力を生成します。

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
- [C++ ロギング](https://gemc.github.io/home/documentation/api/logging/) — 番号付きパラメータを使うメッセージテンプレート、
  フィルタリング、エラー処理。テンプレートメソッドは次回リリースで導入予定
- [スレッドスケーリング](https://gemc.github.io/home/documentation/support/thread_scaling) — マルチスレッドの
  ベンチマークと、スレッド数を変えたスケーリング測定
- [プロファイリング](https://gemc.github.io/home/documentation/support/valgrind_profile) — Valgrind callgrind の
  メトリクスとその読み方
- [Python API リポジトリ](https://github.com/gemc/pygemc)
- [CLAS12 GEMC システムリポジトリ](https://github.com/gemc/clas12-systems)


<br/>

## 貢献

通常のプルリクエストによる貢献を歓迎します。プルリクエストを作成する前に、関連する meson テストを実行し、
変更の範囲を絞ってください。以下を参照してください。

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [CI ワークフローガイド](.github/workflows/README.md)

次回リリースでは、C++ ロギングメソッドが番号付きパラメータを含む完全なメッセージを受け取れるようになる予定です。

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

外部プラグイン内で文字列を連結して渡している呼び出しを移行し、対応する GEMC ヘッダーを使って再ビルドしてください。
移行期間用の `*Template()` メソッドは、引き続き呼び出しを転送するエイリアスとして残ります。
プレースホルダーの規則と動的な診断テキストの扱いについては、
[ロギングガイド](https://gemc.github.io/home/documentation/api/logging/) を参照してください。

英語のロギングカタログは、各コードを管理するリポジトリ内の C++ テンプレートから生成されます。抽出、検証、
インストールのコマンドについては、[メッセージカタログ](translations/README.md) を参照してください。ロギングは
言語を自動検出します。`-language=it` はイタリア語を選択し、`-language=en` は英語を強制的に使用します。
翻訳がない場合は英語にフォールバックします。共有の Claude/Codex ワークフローは、ウェブサイトと README の翻訳に
使用するものと同じ、平日に実行される cron ジョブで、プロジェクトの各言語のカタログを生成します。

次回リリースでは、GUI コントロール、ツールチップ、ジオメトリの説明、アナライザーのメッセージ、SVG ボタンの
キャプションにも同じ言語選択が適用される予定です。[GUI 翻訳](translations/gui/README.md) を参照してください。
Qt Linguist ツールがビルド時に GUI カタログをコンパイルします。標準ダイアログの翻訳には、
Qt のインストール済み言語データが使われます。

<br/>

## 引用

科学研究で GEMC を使用する場合は、以下を引用してください。

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

BibTeX およびその他の引用形式は [`CITATION.md`](CITATION.md) にあります。

<br/>

## ライセンス

GEMC は [Apache License, Version 2.0](LICENSE) の下でライセンスされています。帰属表示とサードパーティへの
謝辞については、[`NOTICE`](NOTICE) を参照してください。本ソフトウェアは、Geant4、CLHEP、Qt、ROOT、SQLite、
Assimp など、個別のライセンスが適用されるサードパーティコンポーネントにも依存しています。

<br/>

## ロードマップ

現在の開発計画については、[プロジェクトロードマップ](https://github.com/orgs/gemc/projects/1/views/4) を参照してください。
