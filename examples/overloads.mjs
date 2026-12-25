// Run the compiler's Wasm provider under Node. A browser can submit the
// same request with CheckedWorker and read result.overloads.events.
import {readFile} from 'node:fs/promises'
import {resolve} from 'node:path'
import {pathToFileURL} from 'node:url'

const {openEngine} = await import(pathToFileURL(resolve(process.argv[2] ?? 'build/browser', 'api.mjs')))
const bytes = await readFile(new URL('./overloads.cpp', import.meta.url))
const engine = await openEngine()
try {
  const result = engine.submit({
    schema: 'cfcpp.request/1', operation: 'check',
    observe: ['overloads'], overload_name: 'pick',
    project: {roots: ['main.cpp'], files: [{path: 'main.cpp', utf8: bytes.toString()}]}
  })
  if (!result.overloads) throw new Error(JSON.stringify(result.diagnostics))
  const calls = new Map()
  for (const event of result.overloads.events) {
    if (event.kind === 'overload.begin') {
      calls.set(event.id, {...event, excluded: [], candidates: []})
      continue
    }
    const call = calls.get(event.attempt)
    if (event.kind === 'lookup.excluded') {
      call.excluded.push(event)
      continue
    }
    if (event.kind === 'overload.end') {
      call.decision = event
      continue
    }
    const start = event.start?.span
    const end = event.end?.span
    const source = start?.file === 'main.cpp' && end?.file === start.file
      ? bytes.toString('utf8', start.begin, end.end) : undefined
    call.candidates.push({id: event.id, source, outcome: event.outcome,
      reason: event.reason, argument: event.argument, ranks: event.ranks})
  }
  console.log(JSON.stringify({truncated: result.overloads.truncated, calls: [...calls.values()]}, null, 2))
} finally {
  engine.close()
}
