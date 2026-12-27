/* cf-test
purpose = "A constexpr constructor can catch an exception from a mem-initializer at compile time in C++26."
clauses = ["expr.const", "except.pre", "except.handle"]
mode = "diagnose"
[cxx20]
code = "E.constexpr"
[cxx23]
code = "E.constexpr"
[cxx26]
mode = "constexpr"
*/
constexpr int fail(int n) {
  if (n > 0)
    throw n; // cf-fail
  return 0;
}
struct Value {
  int x;
  constexpr Value(int n) try : x(fail(n)) {}
  catch (int i) { throw i + 2; }
};
constexpr int check() {
  try {
    Value v(40);
  } catch (int n) {
    return n;
  }
  return 0;
}
static_assert(check() == 42); // cf-call
