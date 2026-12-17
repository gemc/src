<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · [IT](README.it.md) · **日本語** · [FR](README.fr.md) · [中文](README.zh.md)
<!-- TRANSLATIONS:END -->

# GEMC

**GEMC** を使うと、[Geant4](https://geant4.web.cern.ch) で粒子と物質の相互作用を調べることができます。
たとえば「粒子が検出器にどれだけのエネルギーを付与するか」や「標的の背後にあるセンサーに何個の粒子が
到達するか」といった疑問から始められます。Geant4 や C++ の使用経験は必要ありません。

実験装置の構成を Python で記述するか CAD メッシュをインポートし、粒子源を選び、記録する内容を指定します。
GEMC がシミュレーションを実行します。その後、材料を変えたり検出器を動かしたりして結果を比較できます。

## クイックスタート

何もインストールせずに [インタラクティブなノートブック](https://gemc.github.io/home/#try-gemc-in-your-browser)
を試すか、お使いのコンピューターで [初めてのシミュレーション](https://gemc.github.io/home/documentation/quickstart/)
の手順に従ってみてください。[サンプルギャラリー](https://gemc.github.io/home/examples/) には、検出器モデル、
放射線量の計算、光学解析などの例があります。

GEMC とその Python ツールをインストールしたら、標的に向けて 1,000 個の陽子を入射させ、その背後にある
検出器に付与されたエネルギーをプロットしてみましょう。

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

テンプレートから、すぐに使用できる検出器とビームの設定が作成されます。Python スクリプトはジオメトリを
`gemc.db` に保存します。実行後、`gemc-analyzer` が各ヒットで付与されたエネルギーをプロットします。

**次のリリースで追加予定：** `GEMC_HOME` を設定せずに、`gemc-example` を使ってインストール済みの
サンプルをカレントディレクトリにコピーできるようになります。

```shell
gemc-example --list
gemc-example basic/b1
cd b1
./b1.py
gemc b1.yaml -n=10
```

このヘルパーは GEMC に同梱され、同じ GEMC 環境にインストールされたサンプルを使用します。コピー先が
すでに存在する場合は上書きせずに処理を中止します。Python 3 が必要で、ジオメトリスクリプトの実行には
`pygemc` も必要です。

<br/>

## インストール

インストール手順については [インストールガイド](https://gemc.github.io/home/installation/) を参照してください。

Python 環境では Python 3.10〜3.15 を使用します。次のリリースでは、pygemc サブプロジェクトが
インストール済みの Python からサポート対象のバージョンを選択し、両方の環境を管理する予定です。
これには `meson install` 実行時の基本依存パッケージのインストールも含まれます。メッシュの修復と
堅牢なブール演算のプレビューには、`pymeshlab` がサポートする環境でオプションの追加依存パッケージ
`pygemc[mesh]` をインストールする必要があります。


<br/>

## pygemc

[`pygemc`](https://pypi.org/project/pygemc/) を使って検出器を記述し、記録する内容を選びます。
以下は、粒子の通過を記録する、空気で満たされたボリュームを追加する例です。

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

ジオメトリスクリプトでは、SQLite または ASCII 形式のデータベースへの書き込み、PyVista による
ジオメトリの表示、VTK.js ファイルのエクスポートが可能です。

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### PyVista による可視化

PyVista は、GEMC でジオメトリを扱う標準的なワークフローの一部です。Geant4 の実行前に検出器の
ジオメトリを確認したり、ドキュメント用に移植性の高い VTK.js シーンをエクスポートしたり、Python の
ジオメトリスクリプトを編集中に配置や回転の誤りを見つけたりできます。以下に例を示します。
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
        シンチレーターバレル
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
        ブール演算によるソリッド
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

リンクを開くと、GEMC のサンプルから生成されたインタラクティブな PyVista シーンを操作できます。


<br/>

## シミュレーションの実行

GEMC は YAML ファイルと、それに対応するコマンドラインオプションで設定します。簡潔なステアリングファイルで、
ラン番号、イベント数、ジェネレーター、ジオメトリシステム、出力ストリーマー、ワールドボリュームを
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

バッチモードで実行する場合：

```shell
gemc counter.yaml
```

Geant4 の GUI で実行する場合：

```shell
gemc counter.yaml -gui
```

Geant4 マクロのテキストファイルを実行する場合（次のリリースで追加予定）：

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

これに相当する YAML 設定は `geant4_macro: run.mac` です。GEMC は初期化と可視化の設定を終えた後、
GUI または対話型端末に移る前にマクロを実行します。相対パスは作業ディレクトリを基準に解釈されます。
Geant4 がコメント、エイリアス、ネストされた `/control/execute` コマンドを処理します。ファイルが
見つからない場合やコマンドが失敗した場合は、ゼロ以外の終了ステータスが返されます。

バッチモードでは、マクロが `/run/beamOn 100` などのコマンドでイベント生成を制御します。マクロの実行後、
GEMC が `-n` で指定した数のイベントや `-run_weights` で割り当てたイベントを自動的に処理することは
ありません。検出器の条件は `-run` を使って設定します。可視化専用のマクロは、ビーム照射開始コマンドを
含まない限りイベントを生成しません。`geant4_macro` を指定しない場合は、通常どおりイベントを処理します。

Geant4 の画像をオフスクリーンで生成する場合：

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## 出力と解析

出力層はプラグイン方式を採用しています。組み込みのストリーマーは、以下の形式に対応しています。

| 形式    | 備考                                                                                                            |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | 人間が読めるテキスト出力                                                                                         |
| `csv`   | デジタイズされたヒット、シミュレーションの真値情報、生成粒子、追跡された生成粒子を記録するスレッドごとの CSV テーブル |
| `json`  | 構造化されたイベント出力                                                                                         |
| `root`  | ROOT の TTree。ROOT 対応で GEMC をビルドした場合に利用可能                                                      |

次のリリースでは、1 つの GEMC ジョブ内の各ランの出力が、デフォルトで同じファイルに追記される予定です。
`-runs_to_separate_files=true` を有効にすると、検出器の条件を指定するランごとに出力ファイルを分けられます。
たとえば `out_run18305_t0.json` と `out_run18306_t0.json` です。接尾辞 `_t0` は引き続きワーカーを識別します。
ラン単位で集約した出力にはワーカーを示す接尾辞が付きません。以前のランに戻っても、そのランの既存データは
保持されます。ファイルはジョブの終了時に確定します。以前の GEMC 実行で生成されたファイルは上書きされます。

イベントレコードには、検出器の条件を指定するランの番号が、JSON と CSV では `run`、ROOT のヘッダーと
検出器ツリーでは `runNumber`、ASCII のヘッダーでは `run` として記録されます。このフィールドを使って、
複数のランをまとめたファイルから特定のランを選択できます。同じランを再度処理すると、ラン内のイベント番号が
重複することがあります。このオプションは通常のイベント出力とラン出力に適用されます。SRO のファイル命名規則は
SRO の実装で定められています。

次のリリースでは、イベント出力にトラックの生成履歴を含めるオプションが追加される予定です。

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` は、各ヒットの真値情報に `otid` を設定します。`-save_all_ancestors` は
元のトラック ID の記録も有効にし、ヒットを生成した各トラックと、その親をすべてさかのぼった系譜を
重複なく `ancestors` バンクに書き込みます。CSV 出力では別ファイル `_ancestors.csv` を使用します。
ASCII、JSON、ROOT では、このバンクがイベント出力に含まれます。


`gemc-analyzer` を使って、CSV または ROOT ファイルに記録された物理量をプロットします。

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


たとえば、[`b2` サンプル](https://gemc.github.io/home/examples/basic/b2) を `gemc b2.yaml -n=1000` で
実行した後、アナライザーは以下のグラフを生成します。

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
- [C++ ロギング](https://gemc.github.io/home/documentation/api/logging/) — 番号付きパラメーターを使った
  メッセージテンプレート、フィルタリング、エラー処理。テンプレートメソッドは次のリリースで追加予定
- [スレッドのスケーリング](https://gemc.github.io/home/documentation/support/thread_scaling) — マルチスレッドの
  ベンチマークとスレッド数を変えながら行うスケーリング測定
- [プロファイリング](https://gemc.github.io/home/documentation/support/valgrind_profile) — Valgrind の Callgrind による
  測定指標とその読み方
- [Python API リポジトリ](https://github.com/gemc/pygemc)
- [CLAS12 GEMC システムリポジトリ](https://github.com/gemc/clas12-systems)


<br/>

<a id="highlights"></a>

## GEMC の仕組み

ジオメトリと材料は ASCII または SQLite 形式のデータベースに保存されます。GEMC は実行時にこれらを読み込むため、
再コンパイルせずに設計を変更できます。また、GDML ジオメトリをインポートしたり、PyVista でモデルを
プレビューしたり、ランごとに異なるジオメトリを選択したりすることもできます。

トラックの記録、粒子の計数、光学光子の収集、線量の計算といった目的に応じて、組み込みの検出器を選択できます。
独自の検出器応答、磁場、イベントジェネレーター、出力形式を実装するには、C++ プラグインを追加できます。

GUI、コマンドライン、YAML でビームを設定することも、LUND ファイルからイベントを読み込むこともできます。
磁場には多重極磁場を選択するか、ASCII 形式の磁場マップを読み込みます。対話型の Qt ビューアーを使って
粒子の飛跡を追ったり、オフスクリーンで画像を保存したりできます。このプロジェクトでは Meson を使用し、
AMD64 と ARM64 の両方で Linux 用の Docker イメージをテストしています。

![GEMC のアーキテクチャ](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

## 貢献方法

通常のプルリクエストによる貢献を歓迎します。プルリクエストを作成する前に、関連する Meson テストを実行し、
変更を目的に沿った範囲に絞ってください。以下の資料を参照してください。

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [CI ワークフローガイド](.github/workflows/README.md)

次のリリースでは、C++ のロギングメソッドに番号付きパラメーターを含むメッセージ全体を渡せるようになる予定です。

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

外部プラグインで文字列を連結してメッセージを渡している箇所を新しい呼び出し形式に移行し、対応するバージョンの
GEMC ヘッダーを使って再ビルドしてください。移行用の `*Template()` メソッドは、新しいメソッドに呼び出しを
転送するエイリアスとして引き続き使用できます。プレースホルダーの規則と動的に生成される診断メッセージの
扱いについては、[ロギングガイド](https://gemc.github.io/home/documentation/api/logging/) を参照してください。

英語のログメッセージカタログは、各リポジトリで管理されている C++ テンプレートから生成されます。
抽出、検証、インストールのコマンドについては [メッセージカタログ](translations/README.md) を参照してください。
ロギング機能は言語を自動検出します。`-language=it` でイタリア語を選択し、`-language=en` で英語の使用を
強制できます。翻訳がない場合は英語にフォールバックします。Claude/Codex 共通のワークフローでは、ウェブサイトと
README の翻訳に使用する平日の cron ジョブで、プロジェクトの各対応言語のカタログも生成します。

次のリリースでは、GUI のコントロール、ツールチップ、ジオメトリの説明、アナライザーのメッセージ、SVG ボタンの
ラベルにも同じ言語設定が適用される予定です。[GUI の翻訳](translations/gui/README.md) を参照してください。
ビルド時に Qt Linguist ツールが GUI のカタログをコンパイルします。標準ダイアログの翻訳には、Qt の
インストール済み言語データを使用します。

<br/>

## 引用

科学研究で GEMC を使用した場合は、以下の論文を引用してください。

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

BibTeX とその他の引用形式は [`CITATION.md`](CITATION.md) に記載されています。

<br/>

## ライセンス

GEMC は [Apache License, Version 2.0](LICENSE) に基づいて提供されています。帰属表示とサードパーティへの
謝辞については [`NOTICE`](NOTICE) を参照してください。本ソフトウェアは、Geant4、CLHEP、Qt、ROOT、
SQLite、Assimp など、個別のライセンスが適用されるサードパーティ製コンポーネントにも依存しています。

<br/>

## ロードマップ

現在の開発計画については [プロジェクトのロードマップ](https://github.com/orgs/gemc/projects/1/views/4) を
参照してください。

<details>
<summary>ビルド、テスト、パッケージのステータス</summary>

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

</details>
