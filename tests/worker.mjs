import {createInterface} from 'node:readline'
import {pathToFileURL} from 'node:url'
import assert from 'node:assert/strict'

const {openEngine} = await import(pathToFileURL(process.argv[2] + '/api.mjs'))
const engine = await openEngine()
const caps = engine.submit({schema: 'cfcpp.request/1', operation: 'capabilities'}).capabilities
assert.equal(caps.provider, 'wasm64-emscripten/1')
assert.equal(caps.floating_environment, false)
assert.equal(engine.submit('{').job, 'failed')
for await (const line of createInterface({input: process.stdin})) {
  console.log(JSON.stringify(engine.submit(line)))
}
engine.close()
assert.throws(() => engine.submit('{}'), /closed/)
