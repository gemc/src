lund_units_args = [files('lund_generated_units.py'), gemc, '--plugin-path=' + build_root]
if root_dep.found()
    lund_units_args += ['--root']
endif
test('lund_generated_units', python_exe,
     args: lund_units_args,
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gparticle')
