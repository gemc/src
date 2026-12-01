goptions_search = executable(
    'test_goptions_search',
    'goptions_search.cc',
    include_directories: gemc_includes,
    dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps, expat_dep, zlib_dep],
    link_with: [lib_target_maps['goptions'], lib_target_maps['guts']])
test('goptions_search', python_exe,
     args: [files('goptions_search.py'), goptions_search, gemc],
     env: project_test_env, suite: 'goptions')

test('goptions_roundtrip', python_exe,
     args: [files('goptions_roundtrip.py'), gemc, '--plugin-path=' + build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'goptions')
