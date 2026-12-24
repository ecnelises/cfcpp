// Single-threaded Memory64 host for cfcpp modules. The caller owns I/O.
// Addresses are BigInts. Only bounded byte counts become Number indices.
export async function instantiate(bytes, write) {
  let memory
  const free = []
  const live = new Map()
  function release(start, size) {
    let i = 0
    while (i < free.length && free[i].start < start) i++
    if (i && free[i - 1].start + free[i - 1].size === start) {
      const left = free.splice(--i, 1)[0]
      start = left.start
      size += left.size
    }
    if (i < free.length && start + size === free[i].start)
      size += free.splice(i, 1)[0].size
    free.splice(i, 0, {start, size})
  }
  function byte(value, stream = 1n) {
    if (!write || (stream !== 1n && stream !== 2n)) return -1
    write(Number(stream), Uint8Array.of(value))
    return value & 255
  }
  const env = {
    putchar: byte,
    fputc: byte,
    puts(address) {
      const data = new Uint8Array(memory.buffer)
      if (!write || address < 0n || address >= data.length) return -1
      const end = data.indexOf(0, Number(address))
      if (end < 0) return -1
      write(1, data.slice(Number(address), end))
      return byte(10)
    },
    malloc(n) {
      if (n < 0n || n > 67108864n) return 0n
      const size = (n + 15n) & ~15n || 16n
      let i = free.findIndex(block => block.size >= size)
      if (i < 0) {
        const pages = (size + 65535n) / 65536n
        try {
          const start = memory.grow(pages) * 65536n
          release(start, pages * 65536n)
        } catch (error) {
          if (error instanceof RangeError) return 0n
          throw error
        }
        i = free.length - 1
      }
      const block = free[i]
      const start = block.start
      block.start += size
      block.size -= size
      if (!block.size) free.splice(i, 1)
      live.set(start, size)
      return start
    },
    free(address) {
      if (!address) return
      const size = live.get(address)
      if (!size) throw new WebAssembly.RuntimeError("invalid allocation")
      live.delete(address)
      release(address, size)
    }
  }
  const {instance} = await WebAssembly.instantiate(bytes, {env})
  memory = instance.exports.memory
  return instance
}
