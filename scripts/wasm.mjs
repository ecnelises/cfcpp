import {readFile} from 'node:fs/promises'
import {instantiate} from '../lib/runtime/wasm/instance.mjs'

if (process.argv.length !== 3) {
  console.error('usage: node scripts/wasm.mjs program.wasm')
  process.exitCode = 2
} else {
  const instance = await instantiate(await readFile(process.argv[2]), (stream, bytes) => {
    const output = stream === 1 ? process.stdout : process.stderr
    output.write(bytes)
  })
  const main = instance.exports.main
  if (!main || main.length) throw Error('expected a zero-argument main')
  process.exitCode = main() & 255
}
