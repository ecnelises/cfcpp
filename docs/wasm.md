# WebAssembly output

`--target=wasm64` compiles a C++ program into a complete WebAssembly binary with Memory64. It uses cfcpp's existing eight-byte pointers and LP64 layout. This experimental backend emits the module directly from verified CFIR. It needs no external assembler, linker or SDK.

```sh
make -j4
build/bin/cfcpp --target=wasm64 -O2 examples/records.cpp -o build/records.wasm
node scripts/wasm.mjs build/records.wasm
make wasm
```

The runner prints the same three sorted rows as the native example. It passes the return value of a parameterless `main` to the shell, so `examples/sum.cpp` exits with 45. The test target uses a Memory64 engine, tested with Node 24.4. It compares sample programs and selected conformance fixtures with the checked VM at `-O0` and `-O2`. Cases exercise C++20/23/26 range lifetimes, fold constraints, function pointers, union layout and byte transfers. It also validates modules from the split pipeline.

```sh
build/bin/cfcpp-fe --target=wasm64 examples/sum.cpp |
  build/bin/cfcpp-opt -O2 |
  build/bin/cfcpp-codegen -o build/sum.wasm
```

## Calling an export

The exports are `memory` and the selected entry point. Use an `extern "C"` function with `--entry=name` to avoid C++ mangling. A module without runtime imports works directly with `WebAssembly.instantiate(bytes)`. The [instance helper](../lib/runtime/wasm/instance.mjs) also handles cfcpp's runtime imports.

```js
import {readFile} from 'node:fs/promises'
import {instantiate} from './lib/runtime/wasm/instance.mjs'
const instance = await instantiate(await readFile('build/sum.wasm'))
console.log(instance.exports.main()) // 45
```

* Scalars up to 32 bits use i32, 64-bit integers and pointers use i64 (BigInt in JavaScript), and floating values use f32 or f64. Function pointers hold table indices. Zero is the null slot.
* Static bytes and pointer relocations precede a 1 MiB stack. Each instance has one thread. Thread storage belongs to that instance and atomic operations use unshared memory. Instantiate a fresh module per program run. Static startup and teardown require the `main` entry.
* The optional `env` imports are `malloc`, `free`, `putchar`, `puts` and `fputc`. The helper grows the heap by up to 64 MiB, reuses released blocks and forwards byte chunks to `write(stream, bytes)` with stream 1 or 2. Obtain a fresh view of `memory.buffer` after potential growth.
* The target is freestanding. There is no WASI, relocatable object format, dynamic linking, multithreading or variadic ABI. Unsupported instructions and unknown imports are diagnosed. The existing hosted conformance matrix excludes this target.
* Output code runs with ordinary WebAssembly semantics. Use `cfcpp --run` for checked execution and VM limits. Compiling the compiler itself for a browser Worker remains a separate project.
