import createModule from './engine.mjs'

const encode = new TextEncoder()
const decode = new TextDecoder('utf-8', {fatal: true})

function check(status) {
  if (status !== 0) throw new Error('cfcpp ABI failure ' + status)
}

// Only the module owns the handles. The Emscripten malloc/free wrappers take
// numeric offsets, while the exported C ABI takes 64-bit pointers as BigInts.
export async function openEngine() {
  const wasm = await createModule()
  if (wasm._cf_abi_version() >>> 16 !== 1) throw new Error('unsupported cfcpp ABI')
  const slot = wasm._malloc(8)
  if (!slot) throw new Error('cannot allocate cfcpp handle')
  const read = () => new DataView(wasm.HEAPU8.buffer).getBigUint64(slot, true)
  let engine
  try {
    check(wasm._cf_engine_create(0n, 0n, BigInt(slot)))
    engine = read()
  } catch (error) {
    wasm._free(slot)
    throw error
  }
  return {
    get heapBytes() { return wasm.HEAPU8.byteLength },
    submit(request) {
      if (!engine) throw new Error('engine closed')
      const data = encode.encode(typeof request === 'string' ? request : JSON.stringify(request))
      // Let the engine produce its normal oversize diagnostic without growing
      // the Wasm heap to the size of a rejected input.
      const bytes = data.subarray(0, 8 * 1024 * 1024 + 1)
      const p = wasm._malloc(bytes.length || 1)
      if (!p) throw new Error('cannot allocate request')
      let result
      try {
        wasm.HEAPU8.set(bytes, p)
        check(wasm._cf_submit(engine, BigInt(p), BigInt(bytes.length), BigInt(slot)))
        result = read()
        const start = Number(wasm._cf_result_bytes(result, BigInt(slot)))
        const end = start + Number(read())
        if (!start || end > wasm.HEAPU8.byteLength) throw new Error('invalid result buffer')
        return JSON.parse(decode.decode(wasm.HEAPU8.slice(start, end)))
      } finally {
        if (result) wasm._cf_result_release(result)
        wasm._free(p)
      }
    },
    close() {
      if (engine) {
        wasm._cf_engine_release(engine)
        wasm._free(slot)
        engine = 0n
      }
    }
  }
}
