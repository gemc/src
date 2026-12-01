gfield_random_state = executable(
    'test_gfield_random_state',
    'gfield_random_state.cc',
    include_directories: gemc_includes,
    dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps, expat_dep, zlib_dep,
                   dependency('threads')],
    link_with: [lib_target_maps['gfields'], lib_target_maps['gfactory'],
                lib_target_maps['glogging'], lib_target_maps['goptions'], lib_target_maps['guts']],
    export_dynamic: true)
test('gfield_random_state', gfield_random_state,
     args: [files('dipole.yaml'),
            '-plugin_path=' + build_root],
     depends: [plugin_target_maps['gfieldmultipolesFactory']],
     env: project_test_env, suite: 'gfields')

multipole_correctness = executable(
    'test_multipole_correctness',
    'multipole_correctness.cc',
    include_directories: gemc_includes,
    dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps, expat_dep, zlib_dep],
    link_with: [lib_target_maps['gfields'], lib_target_maps['gfactory'],
                lib_target_maps['glogging'], lib_target_maps['goptions'], lib_target_maps['guts']],
    export_dynamic: true)
test('multipole_correctness', multipole_correctness,
     args: [files('multipole_correctness.yaml'), '-plugin_path=' + build_root],
     depends: [plugin_target_maps['gfieldmultipolesFactory']],
     env: project_test_env, suite: 'gfields')

test('multipole_units', python_exe,
     args: [files('multipole_units.py'), gemc, '--plugin-path=' + build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gfields')
