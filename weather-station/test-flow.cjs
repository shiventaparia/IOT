const assert = require('node:assert/strict');
const flow = require('./node-red-flow.json');
const input = flow.find(node => node.type === 'mqtt in');
const validator = flow.find(node => node.type === 'function');
const output = flow.find(node => node.type === 'mqtt out');
assert.equal(input.topic, 'home/weather');
assert.equal(input.datatype, 'json');
assert.deepEqual(input.wires, [[validator.id]]);
assert.deepEqual(validator.wires, [[output.id]]);
assert.equal(output.topic, 'v1/devices/me/telemetry');

const validate = new Function('msg', 'node', validator.func);
const run = payload => validate({ payload }, { warn() {} });
for (const humidity of [0, 58, 100]) {
  const reading = { temperature: 27, humidity };
  assert.deepEqual(JSON.parse(run({ ...reading, extra: true }).payload), reading);
}
for (const humidity of [-1, 101, '58', null, NaN]) {
  assert.equal(run({ temperature: 27, humidity }), null);
}
for (const temperature of [undefined, '27', Infinity]) {
  assert.equal(run({ temperature, humidity: 58 }), null);
}
assert.equal(run(null), null);
console.log('Routing and 12 telemetry checks passed.');

const dashboard = require('./dashboard.json').configuration;
const layout = dashboard.states.default.layouts.main.widgets;
assert.deepEqual(Object.keys(layout).sort(), Object.keys(dashboard.widgets).sort());
const sample = JSON.parse(run({ temperature: 25, humidity: 40 }).payload);
for (const widget of Object.values(dashboard.widgets)) {
  for (const source of widget.config.datasources) {
    assert.ok(dashboard.entityAliases[source.entityAliasId]);
    for (const key of source.dataKeys) {
      assert.ok(Object.hasOwn(sample, key.name), key.name);
    }
  }
}
console.log('Dashboard layout, aliases and telemetry keys passed.');
