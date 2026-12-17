<!-- TRANSLATIONS:START (managed by bin/translate) -->
**Languages:** [EN](README.md) · [IT](README.it.md) · [日本語](README.ja.md) · [FR](README.fr.md) · **中文**
<!-- TRANSLATIONS:END -->

# GEMC

**GEMC** 帮助你使用 [Geant4](https://geant4.web.cern.ch) 研究粒子与物质的相互作用。
你可以从这样的问题入手：一个粒子在探测器中沉积了多少能量，或者有多少粒子能够到达靶后方的传感器。
即使没有 Geant4 或 C++ 的使用经验，也可以轻松入门。

用 Python 描述实验装置，或导入 CAD 网格，选择粒子源，并指定要记录的内容。GEMC 会运行模拟。
随后，你可以更换材料或移动探测器，并比较模拟结果。

## 快速入门

无需安装任何软件即可试用[交互式笔记本](https://gemc.github.io/home/#try-gemc-in-your-browser)，也可以在自己的
计算机上按照[首次模拟教程](https://gemc.github.io/home/documentation/quickstart/)操作。
[示例集](https://gemc.github.io/home/examples/)涵盖探测器模型、辐射剂量计算和光学研究。

安装好 GEMC 及其 Python 工具后，向靶发射 1,000 个质子，并绘制靶后探测器中的能量沉积分布。

```shell
gemc-system-template -s counter
cd counter
./counter.py
gemc counter.yaml -n=1000
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
```

该模板会创建一套可直接使用的探测器和束流配置。Python 脚本将几何信息保存在 `gemc.db` 中。运行结束后，
`gemc-analyzer` 会绘制每次击中的能量沉积分布。

**下一版本将推出的功能：** 使用 `gemc-example` 将已安装的示例复制到当前目录，无需设置
`GEMC_HOME`：

```shell
gemc-example --list
gemc-example basic/b1
cd b1
./b1.py
gemc b1.yaml -n=10
```

该辅助工具随 GEMC 一同发布，使用同一套 GEMC 安装中的示例，并拒绝覆盖已存在的目标目录。
该工具需要 Python 3，运行几何脚本还需要 `pygemc`。

<br/>

## 安装

安装说明请参见[安装指南](https://gemc.github.io/home/installation/)。

Python 环境使用 Python 3.10–3.15。下一版本中，
pygemc 子项目将从已安装的 Python 版本中选择一个受支持的版本，并管理两个环境，包括在执行
`meson install` 时安装核心依赖项。要使用网格修复和稳健的布尔运算预览功能，需要在 `pymeshlab`
支持的环境中安装可选依赖项 `pygemc[mesh]`。


<br/>

## pygemc

使用 [`pygemc`](https://pypi.org/project/pygemc/) 描述探测器并选择要记录的内容。
下面演示如何添加一个填充空气的几何体，用于记录粒子穿越该几何体的情况。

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

几何脚本可以将几何信息写入 SQLite 或 ASCII 数据库、用 PyVista 显示几何模型，或导出 VTK.js 文件：

```shell
./counter.py --factory sqlite
./counter.py -pv
./counter.py -pvvtk counter -pvz 0.25
```

<br/>

### PyVista 可视化

PyVista 是 GEMC 常规几何建模流程的一部分。用户可以在运行 Geant4 之前检查探测器的几何结构，
导出可移植的 VTK.js 场景用于文档，并在编辑 Python 几何脚本时发现位置或旋转设置错误。
以下是一些示例：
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
        桶形闪烁体探测器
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
        布尔实体
      </a>
    </td>
    <td>
      <a href="https://gemc.github.io/home/assets/vtkjs-viewer.html?fileURL=/home/assets/images/examples/cad/cad.vtksz"
         target="_blank" rel="noopener noreferrer">
        <img src="https://gemc.github.io/home/assets/images/examples/cad/gemc_view.png"
             alt="CAD Import PyVista" width="180"><br>
        CAD 导入
      </a>
    </td>
  </tr>
</table>

点击上方链接，即可打开由 GEMC 示例生成的交互式 PyVista 场景。


<br/>

## 运行模拟

GEMC 可通过 YAML 文件或等效的命令行选项进行配置。一个简洁的运行控制文件即可定义运行编号、事件数、
事件生成器、几何系统、输出流处理器和世界体：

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

以批处理模式运行：

```shell
gemc counter.yaml
```

使用 Geant4 图形用户界面（GUI）运行：

```shell
gemc counter.yaml -gui
```

执行 Geant4 宏文本文件（下一版本将推出此功能）：

```shell
gemc counter.yaml -geant4_macro=run.mac
gemc counter.yaml -gui -geant4_macro=vis.mac
```

等效的 YAML 设置为 `geant4_macro: run.mac`。GEMC 在完成初始化和可视化设置后、进入 GUI 或交互式终端前执行该宏。
相对路径以工作目录为基准。Geant4 负责处理注释、别名和嵌套的 `/control/execute` 命令。
如果文件缺失或命令执行失败，程序将返回非零退出状态码。

在批处理模式下，宏通过 `/run/beamOn 100` 等命令控制事件生成。宏执行完毕后，GEMC 不会再自动处理
`-n` 指定的事件数或按 `-run_weights` 分配的事件。GEMC 根据 `-run` 设置探测器条件。
仅用于可视化的宏不会生成事件，除非其中包含启动束流的命令。未指定 `geant4_macro` 时，
常规事件处理流程保持不变。

通过离屏渲染生成 Geant4 图像：

```shell
gemc counter.yaml -n=10 \
  -g4view="[{driver: TOOLSSG_OFFSCREEN, segsPerCircle: 200}]" \
  -g4camera="[{phi: -10*deg, theta: 250*deg}]" \
  -g4light="[{phi: 160*deg, theta: 120*deg}]"
```

<br/>

## 输出与分析

输出层采用插件架构。内置的输出流格式包括：

| 格式    | 说明                                                                                                             |
|---------|------------------------------------------------------------------------------------------------------------------|
| `ascii` | 可直接阅读的文本输出                                                                                             |
| `csv`   | 每个线程分别输出 CSV 表，记录数字化击中、真值信息、生成的粒子以及已跟踪的生成粒子                               |
| `json`  | 结构化事件输出                                                                                                   |
| `root`  | ROOT TTree，仅在构建 GEMC 时启用 ROOT 支持后可用                                                                 |

从下一版本起，同一 GEMC 作业中的多次运行默认会将数据追加写入同一组输出文件。启用
`-runs_to_separate_files=true` 可将不同探测器条件对应的各次运行分别写入独立的文件，例如
`out_run18305_t0.json` 和 `out_run18306_t0.json`。`_t0` 后缀仍用于标识工作线程，汇总后的运行输出不带工作线程后缀。
切换回先前的运行时，该次运行已有的数据会保留。作业退出时，程序完成文件写入并关闭文件。
先前调用 GEMC 生成的同名文件会被覆盖。

事件记录中，用于确定探测器条件的运行编号在 JSON 和 CSV 中记为 `run`，在 ROOT 文件头和探测器树中记为
`runNumber`，在 ASCII 文件头中记为 `run`。可使用该字段从合并文件中筛选特定运行编号对应的事件。
再次处理同一次运行时，运行内的事件编号可能重复。该选项适用于常规事件和运行输出。
SRO 的文件命名方式由其自身实现决定。

下一版本将支持在事件输出中记录径迹来源信息：

```shell
gemc counter.yaml -save_original_track
gemc counter.yaml -save_all_ancestors
```

`-save_original_track` 会在每条击中真值记录中填入 `otid`。`-save_all_ancestors` 也会启用原始径迹 ID，
并写入去重后的 `ancestors` 数据块，其中包含每条产生击中的径迹及其完整的祖先径迹链。
CSV 输出将该数据块写入单独的 `_ancestors.csv` 文件，ASCII、JSON 和 ROOT 则将其包含在事件输出中。


使用 `gemc-analyzer` 绘制 CSV 或 ROOT 文件中某个物理量的分布。

```shell
gemc-analyzer counter_t0_digitized.csv totEdep --kind csv --bins 50
gemc-analyzer out.root E --kind root --detector flux --save energy.png
```


例如，使用 `gemc b2.yaml -n=1000` 运行 [`b2` 示例](https://gemc.github.io/home/examples/basic/b2) 后，
分析器会生成以下图表：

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

## 文档

- [GEMC 主页](https://gemc.github.io/home/)
- [C++ 日志](https://gemc.github.io/home/documentation/api/logging/) — 带编号占位符的消息模板、
  消息过滤和错误处理，模板方法将在下一版本推出
- [线程扩展性](https://gemc.github.io/home/documentation/support/thread_scaling) — 多线程基准测试
  和不同线程数下的扩展性测试
- [性能分析](https://gemc.github.io/home/documentation/support/valgrind_profile) — Valgrind Callgrind 指标
  及其解读方法
- [Python API 仓库](https://github.com/gemc/pygemc)
- [CLAS12 GEMC 系统仓库](https://github.com/gemc/clas12-systems)


<br/>

<a id="highlights"></a>

## GEMC 的工作原理

几何和材料信息存储在 ASCII 或 SQLite 数据库中。GEMC 在运行时读取这些信息，因此修改设计后无需重新编译。
你还可以导入 GDML 几何模型、用 PyVista 预览模型，并为每次运行选择不同的几何模型。

选择内置探测器即可记录径迹、统计粒子数、收集光学光子或计算剂量。
如果需要自定义探测器响应、磁场、事件生成器或输出格式，可以添加 C++ 插件。

你可以通过 GUI、命令行或 YAML 配置束流，也可以从 LUND 文件读取事件。
对于磁场，可以选择多极磁场或加载 ASCII 格式的磁场图。使用交互式 Qt 查看器可以跟踪粒子径迹或离屏保存图像。
该项目使用 Meson，并在 AMD64 和 ARM64 两种架构上测试适用于 Linux 的 Docker 镜像。

![GEMC 架构](https://gemc.github.io/home/assets/images/gemcArchitecture.svg)

## 参与贡献

欢迎通过常规的拉取请求（Pull Request）贡献代码。提交拉取请求前，请运行相关的 Meson 测试，并确保更改范围集中。
请参见：

- [`CONTRIBUTING.md`](CONTRIBUTING.md)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)
- [CI 工作流指南](.github/workflows/README.md)

下一版本中，C++ 日志方法将支持传入带编号参数的完整消息：

```cpp
log->info(0, "Using %1 threads out of %2 available cores.", useThreads, ncores);
```

请将外部插件中使用字符串拼接的日志调用迁移到新接口，并使用匹配的 GEMC 头文件重新构建插件。
过渡期的 `*Template()` 方法将继续保留，作为转发调用的别名。有关占位符的使用规则和动态诊断文本的处理方法，
请参见[日志指南](https://gemc.github.io/home/documentation/api/logging/)。

英文日志消息目录由各自所属仓库中的 C++ 模板生成。有关提取、验证和安装命令，请参见
[消息目录](translations/README.md)。日志系统会自动检测语言，`-language=it` 可选择意大利语，
`-language=en` 可强制使用英语。缺少翻译时，系统会回退到英语。
Claude/Codex 共享工作流通过同一个在工作日运行的 cron 作业生成项目各语言的消息目录，
该作业也负责网站和 README 的翻译。

下一版本中，GUI 控件、工具提示、几何描述、分析器消息和 SVG 按钮文字将统一使用同一语言设置。
请参见 [GUI 翻译](translations/gui/README.md)。Qt Linguist 工具在构建期间编译 GUI 翻译目录，
标准对话框的翻译则使用 Qt 已安装的语言数据。

<br/>

## 引用

如果你在科研工作中使用了 GEMC，请引用以下文献：

> M. Ungaro and the CLAS Collaboration, "The CLAS12 Geant4 simulation," *Nuclear Instruments and Methods
> in Physics Research Section A* **959**, 163422 (2020). https://doi.org/10.1016/j.nima.2020.163422

BibTeX 和其他引用格式见 [`CITATION.md`](CITATION.md)。

<br/>

## 许可证

GEMC 采用 [Apache 许可证 2.0 版](LICENSE) 授权。有关署名和第三方致谢，请参见 [`NOTICE`](NOTICE)。
该软件还依赖于采用各自许可证的第三方组件，包括 Geant4、CLHEP、Qt、ROOT、SQLite 和 Assimp。

<br/>

## 路线图

当前的开发计划请参见[项目路线图](https://github.com/orgs/gemc/projects/1/views/4)。

<details>
<summary>构建、测试和软件包状态</summary>

<table>
  <thead>
    <tr>
      <th width="33%">质量</th>
      <th width="34%">部署</th>
      <th width="33%">文档</th>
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
