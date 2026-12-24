"""Headless integration with fixed, intercepted assets. No HTTP server."""
import time

from playwright.sync_api import sync_playwright


def browser_test(dest, cases, native, times, assets, compare, library):
    origin = "https://cfcpp.invalid/"
    seen, unexpected = [], []
    corrupt = False

    def serve(route):
        req = route.request
        name = req.url.removeprefix(origin)
        if (req.method != "GET" or not req.url.startswith(origin) or req.post_data
                or (name and name not in assets)):
            unexpected.append(req.url)
            route.abort()
        elif not name:
            route.fulfill(content_type="text/html", body="<!doctype html><title>cfcpp test</title>",
                          headers={"Content-Security-Policy":
                                   "default-src 'none'; script-src 'self' 'wasm-unsafe-eval'; "
                                   "worker-src 'self'; connect-src 'self'"})
        else:
            seen.append(name)
            kind = {"js": "text/javascript", "mjs": "text/javascript",
                    "wasm": "application/wasm", "json": "application/json"}
            blob = (dest / name).read_bytes()
            if corrupt and name.startswith("lib-"):
                blob = blob[:-1] + b" "
            route.fulfill(content_type=kind[name.split(".")[-1]], body=blob)

    with sync_playwright() as api:
        browser = api.chromium.launch(channel="chrome", headless=True, chromium_sandbox=True)
        context = browser.new_context(service_workers="block")
        context.route("**/*", serve)
        page = context.new_page()
        page.on("pageerror", lambda error: print("page error", error, flush=True))
        page.goto(origin)
        page.evaluate("""async () => {
          const {CheckedWorker} = await import('./client.mjs')
          globalThis.client = new CheckedWorker()
        }""")
        for case in cases:
            name = case["id"]
            started = time.perf_counter()
            out = page.evaluate("""async ([request, stdlib]) => {
              const t = performance.now()
              const {result,metrics} = await client.submit(request,{stdlib,timeout:16000})
              if (!metrics) throw new Error(request.id + JSON.stringify(result.diagnostics))
              metrics.total = performance.now() - t
              // Check the returned library in the browser without sending 3 MB
              // of headers through the automation bridge for each job.
              if (stdlib) {
                const files = result.manifest.request.project.files.splice(request.project.files.length)
                const digest = await crypto.subtle.digest('SHA-256',new TextEncoder().encode(JSON.stringify(files)))
                metrics.pack = Array.from(new Uint8Array(digest), b => b.toString(16).padStart(2,'0')).join('')
              }
              return {result,metrics}
            }""", [case, name in library])
            assert time.perf_counter() - started < 35, name
            expected = native[name]
            if name in library:
                assert "lib-" + out["metrics"].pop("pack") + ".json" in assets
                files = expected["manifest"]["request"]["project"]["files"]
                del files[len(case["project"]["files"]):]
            compare(name, out["result"], expected)
            times[name]["worker"] = out["metrics"]
        assert seen.count("pack.json") == 1 and set(seen) == set(assets), seen
        timings = page.evaluate("""async ([check,run]) => {
          const report = {}
          for (const request of [check,run]) {
            const samples=[], heaps=[]
            for(let i=0;i<100;i++) {
              const start = performance.now()
              const {result,metrics} = await client.submit(request)
              if (result.job !== 'completed' || result.translation.status !== 'accepted' ||
                  (request === run && result.execution.return.decimal !== '42')) throw Error('warm job')
              samples.push(performance.now()-start)
              heaps.push(metrics.heapBytes)
            }
            samples.sort((a,b) => a-b)
            report[request.id] = {p50:samples[49], p95:samples[94], first:heaps[0], last:heaps[99], peak:Math.max(...heaps)}
          }
          const controller = new AbortController()
          const loop = {...run,id:'stop',limits:{vm_steps:100000000},
            project:{roots:['a'],files:[{path:'a',utf8:'int main(){for(;;){}}'}]}}
          let start
          const busy = client.submit(loop, {signal:controller.signal, onRunning() {
            setTimeout(()=>{start=performance.now();controller.abort()},20)
          }})
          const refused = await client.submit(run).catch(e=>e.message)
          if (refused !== 'cfcpp Worker busy') throw Error('concurrent submission')
          const {result} = await busy
          if(result.job !== 'cancelled' || result.id !== 'stop') throw Error('cancellation')
          report.cancel = performance.now()-start
          const timed = await client.submit(loop,{timeout:1})
          if(timed.result.job !== 'limit') throw Error('deadline')
          const next = await client.submit(run)
          if(next.result.execution.return.decimal !== '42') throw Error('recovery')
          client.close()
          return report
        }""", cases[:2])
        corrupt = True
        rejected = page.evaluate("""async request => {
          try { await client.submit(request, {stdlib:true});return false }
          catch(e) { return /digest mismatch/.test(e.message) }
          finally { client.close() }
        }""", cases[1])
        assert rejected, "corrupt pack accepted"
        assert not unexpected, unexpected
        timings["version"] = browser.version
        timings["assets"] = sorted(set(seen))
        browser.close()
        print("Browser comparisons, 200 warm jobs, cancellation, recovery and pack checks passed")
        return timings
