import {openEngine} from './api.mjs'

const start = performance.now()
// Register the message listener synchronously. A request can arrive before
// the asynchronous Emscripten factory has finished instantiating the module.
const readyEngine = openEngine().then(engine => {
  const query = engine.submit({schema: 'cfcpp.request/1', operation: 'capabilities'})
  return {engine, capabilities: query.capabilities, initialized: performance.now() - start}
})
let library

async function asset(name) {
  const response = await fetch(new URL(name, import.meta.url), {
    credentials: 'omit', redirect: 'error', mode: 'same-origin'
  })
  if (!response.ok) throw new Error('missing cfcpp asset')
  return response
}

async function resources(capabilities) {
  if (library) return library
  const pack = await (await asset('pack.json')).json()
  if (pack.schema !== 'cfcpp.resources/1' || pack.revision !== capabilities.revision ||
      !/^[0-9a-f]{64}$/.test(pack.sha256) || pack.bytes > capabilities.request_bytes)
    throw new Error('incompatible cfcpp pack')
  const data = await (await asset('lib-' + pack.sha256 + '.json')).arrayBuffer()
  const digest = new Uint8Array(await crypto.subtle.digest('SHA-256', data))
  const hex = Array.from(digest, b => b.toString(16).padStart(2, '0')).join('')
  if (hex !== pack.sha256 || data.byteLength !== pack.bytes)
    throw new Error('cfcpp resource digest mismatch')
  const files = JSON.parse(new TextDecoder('utf-8', {fatal: true}).decode(data))
  if (files.length !== pack.files) throw new Error('incomplete cfcpp pack')
  library = files
  return files
}

self.onmessage = async ({data: {request, stdlib}}) => {
  try {
    const {engine, capabilities, initialized} = await readyEngine
    const before = performance.now()
    if (stdlib) {
      const project = request.project
      if (!Array.isArray(project?.files) || (project.resources && project.resources !== 'lib'))
        throw new Error('expected a project with the cfcpp resource root')
      project.files = project.files.concat(await resources(capabilities))
      project.resources = 'lib'
    }
    const ready = performance.now()
    self.postMessage({phase: 'running'})
    const result = engine.submit(request)
    self.postMessage({result, metrics: {
      initialized, resources: ready - before, submit: performance.now() - ready, heapBytes: engine.heapBytes
    }})
  } catch (error) {
    self.postMessage({error: error.message || 'cfcpp Worker failure'})
  }
}
