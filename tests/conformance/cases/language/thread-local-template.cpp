/* cf-test
purpose = "Constant initialization, zero initialization and alignment apply to thread objects."
clauses = ["basic.stc.thread", "basic.start.static", "dcl.constinit"]
mode = "run"
result = 42
hosted = true
*/
thread_local int first = 6;
alignas(16) thread_local constinit int second[3] = {10, 12};
thread_local long long zero;
static_assert(&first == &first);
int main() {
  if (zero || second[2] || reinterpret_cast<unsigned long long>(second) % 16)
    return 1;
  second[2] = ++first;
  return second[0] + second[1] + second[2] + first + 6;
}
