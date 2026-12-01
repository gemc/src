glogger_templates = executable(
    'test_glogger_templates',
    'glogger_templates.cc',
    include_directories: gemc_includes,
    dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps, expat_dep, zlib_dep],
    link_with: [lib_target_maps['glogging'], lib_target_maps['goptions'], lib_target_maps['guts']])

test('glogging_templates',
     python_exe,
     args: [files('glogger_templates.py'), glogger_templates],
     env: project_test_env,
     suite: 'glogging',
     timeout: 180)

glogger_translation = executable(
    'test_glogger_translation',
    'glogger_translation.cc',
    include_directories: gemc_includes,
    dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps, expat_dep, zlib_dep],
    link_with: [lib_target_maps['glogging'], lib_target_maps['goptions'], lib_target_maps['guts']],
    export_dynamic: true)

glogger_translation_plugin = shared_module(
    'glogger_translation_probe',
    'glogger_translation_plugin.cc',
    include_directories: gemc_includes,
    dependencies: declare_dependency(dependencies: [yaml_cpp_dep, clhep_deps, geant4_core_deps])
                  .partial_dependency(compile_args: true, includes: true),
    name_prefix: '',
    name_suffix: 'gplugin',
    override_options: ['b_lundef=false'])

test('glogging_translation',
     python_exe,
     args: [files('glogger_translation.py'), glogger_translation, glogger_translation_plugin, build_root],
     env: project_test_env,
     suite: 'glogging',
     timeout: 180)
