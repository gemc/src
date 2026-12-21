lund_units_args = [files('lund_generated_units.py'), gemc, '--plugin-path=' + build_root]
if root_dep.found()
    lund_units_args += ['--root']
endif
test('lund_generated_units', python_exe,
     args: lund_units_args,
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gparticle')
test('cosine_theta_sampling', python_exe,
     args: [files('cosine_theta_sampling.py'), gemc, build_root],
     depends: plugin_target_maps.values(),
     env: project_test_env, suite: 'gparticle', timeout: 90)

foreach lund_case : ['offsets', 'exhaustion']
    test('lund_input_' + lund_case, python_exe,
         args: [files('lund_event_sequences.py'), gemc, '--plugin-path=' + build_root, lund_case],
         depends: plugin_target_maps.values(),
         env: project_test_env, suite: 'gparticle', timeout: 180)
endforeach
