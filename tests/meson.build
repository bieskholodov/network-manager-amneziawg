# Unit tests for the plugin core. Integration tests that alter host routing or
# require a loaded amneziawg kernel module are run separately on suitable hosts.
cases = files('data/ipacket-cases.txt')

test_conf = executable('test-conf', 'unit/test-conf.c', dependencies: [awg_shared_dep, dl])
test('conf', test_conf, args: plugin, suite: 'unit')

test_service = executable('test-service', 'unit/test-service.c', dependencies: service_core_dep)
test('service', test_service, suite: 'unit')

test_ipacket = executable('test-ipacket', 'unit/test-ipacket.c', dependencies: awg_shared_dep)
test('ipacket', test_ipacket, args: cases, suite: 'unit')
