# Local Worker experiment

This prototype compiles cfcpp's C++ frontend, IR and checked interpreter for a dedicated module Worker. The **host** is Emscripten Memory64 so host indexes and guest addresses both have 64 bits. The **guest** is always the checked VM, including for constant evaluation. The [standalone Wasm output target](wasm.md) has its own ABI. The Worker excludes the native encoders, link driver, subprocess helpers, solver and host project adapter.

## Build and test

With Emscripten 4.0.22 and Node 24.4 on PATH, run the following from the repository root. See [worker.mk](../browser/worker.mk) for compile and link flags.

```sh
make worker-probe
make -j6 worker-test
make -j6 worker-test WORKER_FLAGS='--browser --isolated'
```

The first command runs a C++23 feature probe with Wasm exceptions. The second compares a C11 consumer with the same ABI under Node. The optional last command requires Python Playwright, Chrome with Memory64 and macOS for the isolated runner. The two flags work independently. See `build/worker-report.json` for metrics. Neither test starts a public listener. The browser harness intercepts requests for a fixed set of local assets and rejects any other URL or method.

The probe used emcc 4.0.22-git (`0f3d2e62`), libc++ 200100 and native Wasm exception handling. The macOS arm64 SDK release is `bebaf7e50e31865b0724f17eaa52e161e2dfef5a`, archive SHA-256 `1a3fb183385682e790cf617824681dc72c2b30e8db2afc9189d0dadea9ccd466`. The SDK is a build prerequisite and stays outside Git.

## Client

Serve the generated `build/browser/` files together on a secure origin with JavaScript and WebAssembly MIME types. The [client](../browser/client.mjs) accepts [one checked request](protocol.md) at a time. It loads the compiler on first submission. Supply an optional AbortSignal and a wall timeout in milliseconds.

```js
import {CheckedWorker} from './client.mjs'

const client = new CheckedWorker()
try {
  const {result, metrics} = await client.submit({
    schema: 'cfcpp.request/1', operation: 'run',
    project: {roots: ['main.cpp'], files: [
      {path: 'main.cpp', utf8: 'int main(){return 42;}'}
    ]}
  }, {timeout: 15000})
  console.log(result.execution.return.decimal, metrics)
} finally {
  client.close()
}
```

* Pass `{stdlib: true}` to include the complete target header pack. The Worker verifies revision, file count, byte length and digest before using it. It keeps the decoded pack in memory. Project contents remain local. The manifest contains the full input, including the pack.
* `cancel()` or the deadline terminates the Worker. Stale replies from the discarded instance cannot finish a newer job. A later submission creates a fresh instance. Transport errors reject the promise. A guest trap remains a normal result. The supervisor recycles instances above 384 MiB of Wasm linear memory.
* Use the provider string `wasm64-emscripten/1` when comparing results. To repeat on a native engine, submit `manifest.request` explicitly. Native strict replay requires the same provider. No remote fallback is configured.
* Wasm lacks directed rounding and sticky floating-point exception flags. The build disables folding that requires those features. A run containing floating environment operations fails with `E.worker.fenv`. Constant evaluation keeps the existing ban on environment access. Tests cover signed zero and a bit-preserved NaN payload. Other floating-point results still require individual comparison.

## Inspecting an overload set

Use the existing client with the source from [overloads.cpp](../examples/overloads.cpp)
or an editor buffer. The browser can index [candidate events](protocol.md#overload-observations)
by call site and display the definition, arguments and decision even for
a rejected translation.

```js
const {result} = await client.submit({
  schema: 'cfcpp.request/1', operation: 'check',
  observe: ['overloads'], overload_name: 'pick',
  project: {roots: ['main.cpp'], files: [{path: 'main.cpp', utf8: source}]}
})
console.log(result.overloads, result.diagnostics)
```

Run `node examples/overloads.mjs` after `make worker` for a complete
[example](../examples/overloads.mjs) using the Wasm module under Node.
It prints the grouped candidates without a server or a page.

## Desktop measurements

The Apple Silicon run used engine `18ebf61a` and Chrome 159.0.8154.113 with intercepted local assets. The native C client, isolated native CLI, Node and browser agreed on 36 projects after comparing provider identity separately. The [corpus](../tests/worker.py) checks diagnostics, values, streams, step counts, traces and project inputs. Only the checked VM can run locally under this profile.

| Checked jobs | Count | Native C and isolated CLI | Node and Chrome |
|---|---:|---|---|
| Translation, layout, constant evaluation and three range lifetimes | 7 | Match | Match |
| Unicode and constraint diagnostics, byte streams, numeric values and clock | 8 | Match | Match |
| Allocation and step limits, trace truncation and erroneous reads | 4 | Match | Match |
| Records, ranges and modules | 3 | Match | Match |
| [Integration programs](standards.md#behavior-across-editions) at their first supported edition | 9 | Match | Match |
| Two expected observers, assumption, likelihood conflict and nested fallthrough | 5 | Match | Match |
| Floating environment query | 1 | Returns 1 | Explicit `E.worker.fenv` refusal |

| Measurement | Result |
|---|---:|
| Engine Wasm bytes, raw / gzip | 4,383,203 / 1,400,560 |
| 679 resource files as JSON, raw / gzip | 3,062,581 / 610,650 |
| Cold small check including Worker startup | 121 ms |
| Warm small check / run p95, 100 each | 0.2 / 0.2 ms |
| Records with first pack load | 412 ms |
| Ranges / module project, cached pack | 119 / 888 ms |
| Cancellation request to client result | 0.2 ms |
| Wasm linear memory, initial / after module project | 64 / 374 MiB |

These figures measure local delivery. The client timer includes copying and serialization, without network latency. Linear memory stayed at 392,036,352 bytes over the subsequent 200 warm jobs. The same run checked deadline recovery and refusal of a corrupted pack. Live allocations, process RSS and time to reclaim a terminated Worker were not measured. A physical mobile browser, constrained networks, long-running template workloads and offline persistent caching remain unqualified.

The [macOS runner](../scripts/checked_job.py) accepts only a length-bounded request on stdin and invokes the built driver with fixed flags in an ephemeral directory. It uses the system dyld bootstrap profile, default-deny sandbox rules, reduced environment, process CPU and file limits and an external deadline. It fails closed if the sandbox cannot be applied. This is a local measurement tool for trusted fixtures. It has no enforced total memory ceiling, depends on private macOS sandbox rules and is unsuitable as a public compilation service.
