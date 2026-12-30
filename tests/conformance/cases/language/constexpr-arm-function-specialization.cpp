/* cf-test
purpose = "A discarded ordinary call does not preclude a later function specialization."
clauses = ["basic.def.odr", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> int f(T) { return 0; }
int read() {
  if constexpr (false)
    return f(1);
  return 0;
}
template<> int f(int) { return 42; }
int main() { return read() + f(0); }
