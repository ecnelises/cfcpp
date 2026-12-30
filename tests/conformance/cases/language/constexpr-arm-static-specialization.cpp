/* cf-test
purpose = "Allow a later explicit data specialization after a discarded read of the primary."
clauses = ["basic.def.odr", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
};
int read() {
  if constexpr (false)
    return A<int>::n;
  return 0;
}
template<> int A<int>::n = 42;
int main() { return read() + A<int>::n; }
