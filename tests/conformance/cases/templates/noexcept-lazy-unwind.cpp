/* cf-test
purpose = "A false exception condition allows propagation to the enclosing handler."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <bool N> int run(int x) noexcept(N) {
  if (x == 0)
    throw 40;
  return x;
}
int main() {
  try {
    return run<false>(0);
  } catch (int e) {
    return e + 2;
  }
}
