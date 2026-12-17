# GitHub Actions workflows

This directory contains the CI, deployment, release, documentation, and maintenance workflows for GEMC. This
file is the authoritative overview of the cross-repository `pygemc -> src -> clas12-systems` automation chain.

All GEMC builds call `ci/report_environment.sh` from `ci/build.sh` before configuring or running tests. The
report logs available CPUs, the CPU model, topology, affinity, Docker image, `geant4-config` path and version,
and the contents of `$G4INSTALL/share/Geant4/data`. It is also saved in `logs/01_setup.log` (under `SIM_HOME`
for native builds). Docker build jobs report their Geant4 base image; native macOS jobs report that Docker
is not in use. Missing diagnostic tools or data directories are reported without stopping the build.
Thread-scaling runtime jobs call the same helper before running GEMC; ThreadScale also reports thread counts,
strategy, and replicas for the selected workload. This shared report is upcoming in the next release.

## End-to-end dependency chain

A direct GEMC change follows this path:

```text
src push to main
  -> Test
  -> Deploy
     -> Binary Tarballs
     -> Triggers clas12-systems test
        -> clas12-systems Test after gemc/src deploy
        -> clas12-systems Deploy
        -> clas12-systems Binary Tarballs
```

A pygemc-only change runs the GEMC compatibility test but does not deploy; publishing images requires a commit
in `src`:

```text
pygemc push to main
  -> Trigger GEMC compatibility test
  -> src Test after pygemc
     -> reusable jobs from src Test   (no Deploy)
```

The pygemc test workflow and its GEMC dispatcher are separate push workflows; the dispatch does not wait for the
standalone pygemc test matrix.

## Deployment authorization

`Deploy` publishes development images after a successful same-repository `Test` run for a push to `main`.
Publishing a GitHub release other than `dev` builds images from the release commit and prefixes the image
tags with the release version, such as `0.6-ubuntu-24.04` (upcoming in the next release).
`Test after pygemc` only validates compatibility.

## Build, test, and deployment workflows

- [`test.yml`](test.yml) — **Test**
  - Trigger: pull requests, merge queue runs, pushes to `main`, and `workflow_call`.
  - Effect: validates generated message catalogs, then builds and tests the operating-system and architecture
    matrix.
  - Upcoming in the next release: the catalog job checks freshness, required language files, metadata, keys,
    placeholders, percent escapes, and whitespace without agents. Meson also tests actual project-language
    output, overrides, and English fallback. Missing messages report coverage while retaining English fallback.
  - GUI TS catalogs are checked for contexts, plural forms, Qt placeholders, rich text, accelerators, and filters.
    Qt-enabled Meson tests check GUI source freshness, actual widgets/dialogs, command routing, and relocation.
  - Downstream: `Deploy` only for a successful push to `main`.
- [`thread_scaling.yml`](thread_scaling.yml) — **Thread Scaling**
  - Trigger: pull requests, pushes to `main`, a weekly schedule, published releases, and manual dispatch.
  - Effect: builds one optimized GEMC artifact, then uses ThreadScale's standalone `test_scaling` command to
    measure the scintillator-barrel and Cherenkov examples sequentially over the CPUs visible to one hosted
    runner and publish a combined scaling table and plots.
  - Environment: both compilation and benchmark jobs use `ghcr.io/gemc/g4install:11.4.3-ubuntu-26.04`, with
    GEMC dependencies installed explicitly. Benchmarks use the fresh build artifact from the same run.
  - Profiles: pull requests and pushes use a short single sweep; weekly and release runs use four replicated
    sweeps and update the generated result section in the root README.
- [`valgrind_profile.yml`](valgrind_profile.yml) — **Valgrind Profile**
  - Trigger: completion of `Test` on `main`, or manual dispatch with an event count.
  - Effect: builds one profile (debug) GEMC per matrix example and generates its geometry, then the
    [Callgrinder action](https://github.com/gemc/Callgrinder) runs it under callgrind and reports a per-category
    and per-routine CEst summary. All profiling and summarizing is done by the action; the categories come from
    `ci/callgrinder.json`.
  - Examples: `basic/scintillator_barrel`, `fields/torus` (a muon beam is injected into the field-display
    card), `optical/cherenkov`, `optical/mirrors`, and `advanced/sro`. The manual-dispatch `events` input
    overrides the default (100). The `guidance` job runs Callgrinder's `report` mode to aggregate the tables and
    publish the qcachegrind reading guide. Digitization, SRO, and field categories are discovered from the
    profile (`::digitizeHit`, `::stream_hit`, `GField_*::GetFieldValue`), so plugins appear on their own.
- [`test_after_pygemc.yml`](test_after_pygemc.yml) — **Test after pygemc**
  - Trigger: API or manual `workflow_dispatch`; the upstream dispatcher selects `main`.
  - Effect: calls the reusable jobs in `test.yml` against the current pygemc source consumed by GEMC.
  - Downstream: none; this workflow validates pygemc compatibility only and does not deploy.
- [`deploy.yml`](deploy.yml) — **Deploy**
  - Runs after `Test` on `main` and on publication of a non-`dev` release.
  - Publishes per-architecture images and manifests to GHCR, mirrors manifests to Docker Hub and exports logs.
    Development runs also export Linux tarballs. `Release Tarballs` builds the versioned archives.
  - Debug image: also publishes an amd64 `ghcr.io/gemc/src:<gemc>-ubuntu-26.04-debug` built with debug symbols
    (`build.sh profile`) on the g4install debug base, so gemc, Geant4, and CLHEP all carry symbols. It is a
    profiling image (used by the Valgrind Profile workflows here and in clas12-systems), published alongside
    the release image, not a replacement, and it has no binary tarball.
  - Only development deployments feed `Binary Tarballs` and the CLAS12 compatibility-test dispatcher.
- [`binary_tarballs.yml`](binary_tarballs.yml) — **Binary Tarballs**
  - Trigger: completion of `Deploy`.
  - Attaches Linux tarballs to the `dev` release after a successful development deployment in this repository
    and tests the published archives.
- [`sanitize.yml`](sanitize.yml) — **Sanitize**
  - Trigger: pull requests, merge queue runs, pushes to `main`, or manual dispatch.
  - Effect: runs the sanitizer matrix and uploads sanitizer logs.
- [`pr-docker-image.yml`](pr-docker-image.yml) — **PR Docker Image**
  - Trigger: pull request open, update, and reopen events.
  - Upcoming in the next release: builds AlmaLinux previews for amd64 and arm64 with read-only permissions,
    exporting OCI archives as one-day artifacts. Fork contributors do not need repository write access.
- [`pr-docker-image-publish.yml`](pr-docker-image-publish.yml) — **Publish PR Docker Image**
  - Trigger: completion of `PR Docker Image`, or a PR close event through `pull_request_target`.
  - Upcoming in the next release: validates the successful source workflow and matches its repository,
    head branch, and commit to exactly one current open PR, including fork PRs with empty event PR arrays.
    Skopeo copies the two archives from that exact run to GHCR and Buildx creates the preview manifest.
    Destination tags come from trusted configuration; artifacts never supply commands or destinations.
  - Publication checks out only the trusted workflow commit and never builds or executes PR code or images.
    It rechecks the PR before publishing and shares a concurrency group with close-event cleanup.
    Cleanup checks out no code, removes only versions exclusively tagged for that PR, and reports API errors.
  - Both workflows must be present on the default branch before fork previews can publish. Existing fork PRs
    need a new build after the change lands. Under the GHCR package's **Manage Actions access**, `gemc/src`
    needs Write access to publish and Admin access to delete versions; collaborator access stays unchanged.

## Release workflows

- [`release_tarballs.yml`](release_tarballs.yml) — **Release Tarballs**
  - Trigger: a published release or a manual dispatch naming a stable release tag.
  - Effect: builds Linux and macOS release archives and attaches them to the non-`dev` release.
- [`macos_tarball.yml`](macos_tarball.yml) — **macOS GEMC Binary Tarball**
  - Trigger: daily at 05:00 UTC or manual dispatch.
  - Effect: builds and tests GEMC natively on Apple Silicon and updates the selected release.
- [`dev_release.yml`](dev_release.yml) — **Nightly Dev Release**
  - Trigger: daily at 01:44 UTC or manual dispatch.
  - Effect: `gemc/DRelease@v1` moves the `dev` tag and updates the development prerelease,
    preserving its assets. Notes include commits after the latest version tag's date.
  - Upcoming in the next release: DRelease replaces duplicated release steps and the fixed start date.
    Publication is serialized, and notes are generated in the runner's temporary directory.

## Documentation, security, and maintenance workflows

- [`doxygen.yml`](doxygen.yml) — **Doxygen**
  - Trigger: non-Markdown pushes to any branch or manual dispatch.
  - Effect: builds documentation and deploys GitHub Pages from `main`.
- [`codeql.yml`](codeql.yml) — **CodeQL Advanced**
  - Trigger: non-Markdown pushes and pull requests targeting `main`.
  - Effect: performs Actions, C/C++, and Python security analysis.
- [`cleanup.yml`](cleanup.yml) — **Cleanup old artifacts and GHCR images**
  - Trigger: daily at 03:00 UTC or manual dispatch, with a dry-run option.
  - Effect: removes expired artifacts, stale managed image tags, and unreferenced child manifests.
- [`rerun_failed_matrix.yml`](rerun_failed_matrix.yml) — **Retry Failed Matrix Jobs**
  - Trigger: completion of Test, Sanitize, Deploy, Binary Tarballs, or Release Tarballs.
  - Effect: on attempt 1, retries failed jobs only when the run failed or timed out and at least half of the
    counted matrix jobs succeeded.
- [`trigger_c12s_tests.yml`](trigger_c12s_tests.yml) — **Triggers clas12-systems test**
  - Trigger: completion of `Deploy`.
  - Dispatches the CLAS12 compatibility workflow using `CLAS12_SYSTEMS_PAT` after a successful development
    deployment in this repository.

## Cross-repository contracts

Workflow filenames and displayed `name` values are interfaces, not cosmetic labels:

- `gemc/pygemc` dispatches `test_after_pygemc.yml`; renaming it requires changing
  `pygemc/.github/workflows/trigger_src_tests.yml`.
- `Deploy` matches the exact workflow name `Test` for a `push` event.
- `test_after_pygemc.yml` calls `test.yml` through `workflow_call`; keep the shared matrix in `test.yml`.
- `trigger_c12s_tests.yml` dispatches `gemc/clas12-systems` file `test_after_src.yml`.
- The CLAS12 Deploy workflow matches the exact name `Test after gemc/src deploy`.
- `thread_scaling.yml` checks out the standalone command from public `gemc/ThreadScale`. It temporarily uses
  `main` because `test_scaling` was added after `v1.0.1`; switch back to the moving `v1` major tag after the
  next immutable ThreadScale release contains the command.

The local checkout paths used by developers are sibling repositories, but Actions dispatches use repository and
workflow identifiers hosted by GitHub.

## Secrets, variables, and privileges

- `CLAS12_SYSTEMS_PAT` authorizes the cross-repository CLAS12 workflow dispatch.
- `DOCKERHUB_USERNAME` and `DOCKERHUB_TOKEN` enable Docker Hub login and mirroring.
- `DOCKERHUB_REPO` optionally overrides the default `gemc/gemc` Docker Hub target.
- `GITHUB_TOKEN` handles GHCR, artifacts, releases, tags, Pages, and same-repository Actions API operations.

Privileged `workflow_run` jobs must retain conclusion, same-repository, branch, workflow-name, and event checks.
Release and cross-repository publication must never accept untrusted PR runs. The PR preview publisher is a
separate, limited path: it accepts image data from validated PR builds, uses trusted code and destination tags,
and never executes PR content with write credentials. Do not replace its build trigger with
`pull_request_target`.

## Concurrency, retries, and skipped runs

Most long-running workflows use concurrency groups with `cancel-in-progress: true`, so a newer run for the same
ref or source run can cancel older work. `Deploy` is the exception: it uses a shared `gemc-deploy-<ref>` group
with `cancel-in-progress: false`, so concurrent deploys queue and run in turn instead of racing on identical
image tags or being skipped.

GitHub creates a `workflow_run` workflow before evaluating its job-level `if`. Consequently,
`Retry Failed Matrix Jobs` appears as skipped after successful watched workflows. This is expected. Failed
Deploy runs can similarly create gated Binary Tarballs and CLAS12-dispatch runs.

## Safe workflow changes

When changing a cross-repository workflow filename or displayed `name`:

1. Add the new target workflow first.
2. Update every caller and `workflow_run.workflows` list.
3. Remove the old entry point only after the callers are deployed.
4. Keep privileged workflow guards and least-privilege permissions intact.
5. Validate YAML, line wrapping, and `git diff --check` before pushing.

For coordinated changes to this chain, publish `clas12-systems` before `src`, and `src` before `pygemc`.

Local companion guides:

- [CLAS12 workflow guide][clas12-workflows]
- [pygemc workflow guide][pygemc-workflows]

[clas12-workflows]: https://github.com/gemc/clas12-systems/blob/main/.github/workflows/README.md
[pygemc-workflows]: https://github.com/gemc/pygemc/blob/main/.github/workflows/README.md
