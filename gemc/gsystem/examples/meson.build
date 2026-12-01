material_optics = executable('test_material_optics', 'material_optics.cc',
    include_directories: gemc_includes,
    dependencies: application_test_dependencies,
    link_with: all_libs)
test('material_optics', material_optics, suite: 'gsystem')
