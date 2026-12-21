event_dispenser_preparation = executable('test_event_dispenser_preparation',
    'event_dispenser_preparation.cc',
    include_directories: gemc_includes,
    dependencies: application_test_dependencies,
    link_with: all_libs,
    export_dynamic: true)
test('event_dispenser_preparation', event_dispenser_preparation,
     args: ['-n=0'], env: project_test_env, suite: 'eventDispenser')
test('event_dispenser_preparation_weighted', event_dispenser_preparation,
     args: ['-n=0', '-run_weights=' + meson.current_source_dir() / 'runWeights.txt'],
     env: project_test_env, suite: 'eventDispenser')
test('run_allocation_seed', python_exe,
     args: [files('run_allocation_seed.py'), gemc, build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'eventDispenser')
