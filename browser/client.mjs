// A synchronous Wasm call cannot handle cancellation messages. The supervisor
// owns the deadline and discards the entire Worker on cancellation or failure.
export class CheckedWorker {
  #worker
  #pending

  #finish(worker, outcome, discard) {
    if (this.#worker !== worker || !this.#pending) return
    const {resolve, reject, cleanup} = this.#pending
    this.#pending = undefined
    cleanup()
    if (discard) {
      this.#worker = undefined
      worker.terminate()
    }
    if (outcome.error) reject(new Error(outcome.error))
    else resolve(outcome)
  }

  submit(request, {stdlib = false, timeout = 30000, signal, onRunning} = {}) {
    if (this.#pending) return Promise.reject(new Error('cfcpp Worker busy'))
    if (!Number.isFinite(timeout) || timeout < 1 || timeout > 2147483647)
      return Promise.reject(new Error('invalid timeout'))
    return new Promise((resolve, reject) => {
      const worker = this.#worker ??= new Worker(new URL('./worker.mjs', import.meta.url), {type: 'module'})
      const cancel = () => this.cancel()
      const timer = setTimeout(() => this.#stop('limit', 'E.worker.timeout'), timeout)
      this.#pending = {resolve, reject, id: typeof request?.id === 'string' ? request.id : null,
        cleanup() {
          clearTimeout(timer)
          signal?.removeEventListener('abort', cancel)
        }}
      if (signal?.aborted) return cancel()
      signal?.addEventListener('abort', cancel, {once: true})
      worker.onmessage = ({data}) => {
        if (worker !== this.#worker) return
        if (data.phase === 'running') {
          onRunning?.()
          return
        }
        this.#finish(worker, data, !!data.error || data.metrics.heapBytes > 384 * 1024 * 1024)
      }
      worker.onerror = worker.onmessageerror = () =>
        this.#finish(worker, {error: 'cfcpp Worker failed to load or run'}, true)
      try {
        worker.postMessage({request, stdlib})
      } catch (error) {
        this.#finish(worker, {error: error.message}, true)
      }
    })
  }

  #stop(job, code) {
    if (!this.#pending) return false
    this.#finish(this.#worker, {result: {
      schema: 'cfcpp.result/1', job, id: this.#pending.id, stage: 'worker',
      diagnostics: [{code, severity: 'error', message: job, location: {file: '', line: 0, column: 0}}]
    }}, true)
    return true
  }

  cancel() { return this.#stop('cancelled', 'E.cancelled') }
  close() {
    this.cancel()
    this.#worker?.terminate()
    this.#worker = undefined
  }
}
