import assert from 'node:assert/strict'
import {spawnSync} from 'node:child_process'
import {readFileSync} from 'node:fs'
import {resolve} from 'node:path'
import {instantiate} from '../lib/runtime/wasm/instance.mjs'

const bin = resolve(process.argv[2] ?? 'build/bin')
const tool = (name, flags, input, status = 0) => {
  const result = spawnSync(resolve(bin, name), flags, {input, timeout: 60000, maxBuffer: 16 << 20})
  assert.equal(result.status, status, result.error?.message || result.stderr.toString())
  return status ? result.stderr.toString() : result.stdout
}
const compile = (source, ...flags) =>
  tool('cfcpp', ['--target=wasm64', ...flags, '-', '-o', '-'], source)

let passed = 0
async function check(bytes, expected, text = '') {
  assert.ok(WebAssembly.validate(bytes))
  const output = []
  const instance = await instantiate(bytes, (fd, chunk) => {
    assert.equal(fd, 1)
    output.push(chunk)
  })
  assert.equal(instance.exports.main(), expected)
  assert.equal(Buffer.concat(output).toString(), text)
  passed++
}

async function compareVM(source, flags, value, output = '') {
  const reference = JSON.parse(tool('cfcpp', ['--json', '--run', ...flags, source]))
  assert.equal(reference.result, value, source)
  assert.equal(reference.stdout, output, source)
  const module = tool('cfcpp', ['--target=wasm64', ...flags, source, '-o', '-'])
  await check(module, reference.result, reference.stdout)
}

// Selected freestanding fixtures. Keep the hosted matrix independent of Node.
const fixtures = [
  [20, 'language/range-for-lifetime-old'],
  [23, 'language/range-for-lifetime-order'],
  [26, 'language/range-for-lifetime-order'],
  [26, 'templates/constraint-fold'],
  [23, 'library/atomic-dynamic-order'],
  [23, 'language/active-union-common'],
  [23, 'language/adl-member-pointer'],
  [23, 'language/auto-function-pointer'],
  [23, 'language/auto-pointer-ref'],
  [23, 'language/anonymous-union-alignment'],
  [23, 'language/bit-field-aggregate'],
  [23, 'language/byte-transfer-aggregate'],
  [23, 'language/byte-transfer-std-bit-cast-enum']
]

for (const opt of ['-O0', '-O2']) {
  for (const [name, value, output] of [
    ['sum', 45], ['geometry', 42, 'hello cfcpp\n'],
    ['records', 0, '1 lime\n3 apple\n3 olive\n'], ['generator', 0, '7\n9\n11\n19\n']
  ]) {
    await compareVM('examples/' + name + '.cpp', [opt], value, output)
  }
  for (const [edition, name] of fixtures)
    await compareVM('tests/conformance/cases/' + name + '.cpp', [opt, '-std=c++' + edition], 42)
  for (const edition of ['20', '23', '26']) {
    const source = readFileSync('examples/range-lifetime.cpp')
    await check(compile(source, opt, '-std=c++' + edition), edition === '20' ? 1 : 0)
  }
  await check(compile(`
#if __STDC_HOSTED__ || !defined(__wasm64__) || defined(__APPLE__) || defined(__linux__)
#error wrong data model
#endif
static_assert(sizeof(long)==8 && sizeof(void*)==8);
int a[4]={7,8,9,10}; int *p=&a[2];
int fact(int n) { return n<=1 ? 1 : n*fact(n-1); }
int (*f)(int)=fact;
int main(){int b[4]={}; for(int i=0;i<4;i++) b[i]=*(p+i-2);
  return f(4)+b[1]+b[3];}`, opt), 42)
  await check(compile(`
extern "C" int putchar(int);
struct Log { Log(){putchar(65);} ~Log(){putchar(66);} }; Log x;
int main(){ putchar(0); return 42; }`, opt), 42, 'A\0B')
  await check(compile(`
struct S { long a[8]; };
int main(){ S a{{40,2}},b{}; b=a; return int(b.a[0]+b.a[1]); }`, opt), 42)
  const api = compile(`
extern "C" long eval(long x, unsigned int y, double z, signed char a) {
  long r = x + long(z * 2.5) + (y >> 30);
  return (a < 0 && z >= 0.5 && z <= 4.5 && y > 10) ? r : -r;
}`, opt, '--entry=eval')
  const {instance} = await WebAssembly.instantiate(api)
  for (const n of [1n, 9007199254740993n, -12345678901234n]) {
    assert.equal(instance.exports.eval(n, -1, 4.5, 255), n + 14n)
    assert.equal(instance.exports.eval(n, -1, 4.5, 127), -n - 14n)
  }
  passed++
}
const ir = tool('cfcpp-fe', ['--target=wasm64-unknown-unknown', 'examples/sum.cpp'])
const optimized = tool('cfcpp-opt', ['-O2'], ir)
const split = tool('cfcpp-codegen', ['-o', '-'], optimized)
await check(split, 45)
assert.deepEqual(split, tool('cfcpp-codegen', ['-o', '-'], optimized))
for (const [source, flag, code] of [
  ['int main(){}', '-S', 'E.wasm.output'],
  ['int main(){}', '-c', 'E.wasm.output'],
  ['int test() {return 0;}', '-O0', 'E.wasm.entry'],
  ['int missing(); int main(){return missing();}', '-O2', 'E.wasm.symbol'],
  ['int v(int x,...){return x;} int main(){return v(1,2);}', '-O0', 'E.wasm.unsupported']
]) {
  const msg = tool('cfcpp', ['--json', '--target=wasm64', flag, '-', '-o', '-'], source, 1)
  assert.equal(JSON.parse(msg).code, code)
}
console.log(`${passed} WebAssembly executions, 5 rejection cases passed`)
