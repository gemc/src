# Repository-wide build, catalog, and application integration tests.
# Module-specific tests live in gemc/<module>/examples/.

system_template = find_program('gemc-system-template', dirs: [venv_bin])

test('example_copy', python_exe,
     args: [files('example_copy.py')], env: test_env, suite: 'examples')

test('geant4_pkgconfig', python_exe,
     args: [files('geant4_pkgconfig.py')], env: project_test_env, suite: 'build')

test('gui_catalogs', python_exe,
     args: [files('qt_catalogs.py')], env: project_test_env, suite: 'gui')
test('gui_catalog_freshness', python_exe,
     args: [files('../ci/qt_catalogs.py'), 'check'], env: project_test_env, suite: 'gui')

gui_probe_dependencies = application_test_dependencies
gui_probe_arguments = []
physics_switching = executable(
    'test_physics_switching',
    files('physics_switching.cc', '../gemc_options.cc') + qrc_gemc_sources,
    include_directories: gemc_includes,
    dependencies: gui_probe_dependencies,
    link_with: all_libs,
    export_dynamic: true)
foreach mode : ['serial', 'tasking', 'mt', 'gui']
    test('physics_switching_' + mode, python_exe,
         args: [files('physics_switching.py'), physics_switching, meson.project_source_root(), mode],
         env: project_test_env, suite: 'gphysics', timeout: 300)
endforeach
if qt6_svg_dep.found()
    gui_probe_dependencies += qt6_svg_dep
    gui_probe_arguments += '-DGEMC_TEST_QTSVG'
endif
gui_translation = executable(
    'test_gui_translation',
    files('gui_translation.cc', '../gemc_options.cc') + qrc_gemc_sources,
    include_directories: gemc_includes,
    dependencies: gui_probe_dependencies,
    cpp_args: gui_probe_arguments,
    link_with: all_libs,
    export_dynamic: true)
test('gui_translation', python_exe,
     args: [files('gui_translation.py'), gui_translation, meson.project_source_root(), qt_gui_lrelease],
     env: project_test_env, suite: 'gui', timeout: 300)

test('glogging_catalogs',
     python_exe,
     args: [files('message_catalogs.py')],
     env: project_test_env,
     suite: 'glogging')

test('glogging_catalog_freshness',
     python_exe,
     args: [files('../ci/extract_messages.py'), 'extract', '--check'],
     env: project_test_env,
     suite: 'glogging')

test('glogging_project_catalogs',
     python_exe,
     args: [files('../ci/extract_messages.py'), 'validate-tree'],
     env: project_test_env,
     suite: 'glogging')

test('glogging_project_languages',
     python_exe,
     args: [files('glogger_catalog_runtime.py'), gemc, meson.project_source_root() / 'translations'],
     env: project_test_env,
     suite: 'glogging',
     timeout: 180)

test('geant4_macro',
     python_exe,
     args: [files('geant4_macro.py'), gemc],
     env: project_test_env,
     suite: 'macro',
     timeout: 180)

test('ascii_map_rotation', python_exe,
     args: [files('ascii_map_rotation.py'), gemc, '-plugin_path=' + build_root],
     depends: plugin_target_maps['gfieldasciimapFactory'],
     env: project_test_env, suite: 'gfields', timeout: 60)

run_preparation_probe = shared_module('run_preparation_probe',
    'run_preparation_plugin.cc',
    include_directories: gemc_includes,
    dependencies: declare_dependency(dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps])
                  .partial_dependency(compile_args: true, includes: true),
    name_prefix: '',
    name_suffix: 'gplugin',
    override_options: ['b_lundef=false'])
test('run_preparation', python_exe,
     args: [files('run_preparation.py'), gemc, run_preparation_probe,
            '--plugin-path=' + build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'eventDispenser', timeout: 180)

g4objects = {
    'G4Box'    : '10 10 10 cm',
    'G4Tubs'   : '0, 20, 40, 0, 360 cm deg',
    'G4Cons'   : '10 20 30 40 10 0 360 cm deg',
    'G4Trd'    : '30 10 40 15 60 cm',
    'G4TrapRAW': '10 20 30 40',
    'G4TrapG'  : '60 20 5 40 30 40 10 16 10 14 10 cm deg'
}

# --- basic 'test' system: create → build → run gemc ---

test_dir = join_paths(build_root, 'test')
run_command('mkdir', '-p', test_dir, check: true)

test('api_create_system',
     system_template,
     is_parallel: false,
     env: test_env,
     args: ['-s', 'test'],
     workdir: build_root,
     priority: 5)

foreach format : ['ascii', 'sqlite']
    test('api_build_geometry_for_format_' + format,
         python_exe,
         is_parallel: false,
         env: test_env,
         args: ['test.py', '-f', format],
         workdir: test_dir,
         priority: -1)
    test('api_run_gemc_for_format_' + format,
         gemc,
         args: ['test.yaml', '-gsystem="[{name: test, factory: ' + format + '}]"'],
         workdir: test_dir,
         is_parallel: false,
         env: project_test_env,
         priority: -2)
endforeach

# --- per-solid: create → build → run gemc ---

foreach volume : g4objects.keys()
    test_name      = 'test_' + volume
    yaml_file      = test_name + '.yaml'
    python_main    = test_name + '.py'
    solid_test_dir = join_paths(build_root, test_name)
    run_command('mkdir', '-p', solid_test_dir, check: true)

    test('api_create_template_system_with_' + volume,
         system_template,
         is_parallel: false,
         env: test_env,
         args: ['-s', test_name],
         workdir: build_root,
         priority: 4)

    foreach format : ['ascii', 'sqlite']
        test('api_build_geometry_with_' + volume + '_format_' + format,
             python_exe,
             is_parallel: false,
             env: test_env,
             args: [python_main, '-f', format],
             workdir: solid_test_dir,
             priority: -4)
        test('api_run_gemc_with_' + volume + '_format_' + format,
             gemc,
             args: [yaml_file, '-gsystem="[{name: ' + test_name + ', factory: ' + format + '}]"'],
             workdir: solid_test_dir,
             is_parallel: false,
             env: project_test_env,
             priority: -30)
    endforeach
endforeach

sparse_hit_collections = executable('test_sparse_hit_collections',
    files('sparse_hit_collections.cc', '../gemc_options.cc') + qrc_gemc_sources,
    include_directories: gemc_includes,
    dependencies: gui_probe_dependencies,
    link_with: all_libs,
    export_dynamic: true)
if root_dep.found()
    root_sparse_fixture = executable('test_root_sparse_fixture',
        files('root_sparse_fixture.cc', '../gemc_options.cc') + qrc_gemc_sources,
        include_directories: gemc_includes,
        dependencies: gui_probe_dependencies,
        link_with: all_libs,
        export_dynamic: true)
    test('root_event_association', python_exe,
         args: [files('root_event_association.py'), gemc, get_option('prefix'), root_sparse_fixture, '--plugin-path=' + build_root],
         depends: plugin_target_maps.values(),
         env: project_test_env, suite: 'gstreamer', timeout: 180)
endif
run_normalization = executable('test_run_normalization',
    files('run_normalization.cc', '../gemc_options.cc') + qrc_gemc_sources,
    include_directories: gemc_includes,
    dependencies: gui_probe_dependencies,
    link_with: all_libs,
    export_dynamic: true)
run_output_args = [files('run_output_files.py'), gemc, run_normalization, '--plugin-path=' + build_root]
if root_dep.found()
    run_output_args += '--root'
endif
test('run_output_files', python_exe,
     args: run_output_args,
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gstreamer', timeout: 180)
test('sparse_hit_collections', python_exe,
     args: [files('sparse_hit_collections.py'), sparse_hit_collections, get_option('prefix'), '--plugin-path=' + build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gactions', timeout: 180)
test('serial_output', python_exe,
     args: [files('serial_output.py'), gemc, get_option('prefix'), run_normalization, '--plugin-path=' + build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gactions', timeout: 180)
