/* cf-test
purpose = "A constexpr function-try-block handles constant exceptions beginning in C++26"
clauses = ["except.handle", "expr.const"]
mode = "diagnose"
[cxx20]
code = "E.constexpr"
[cxx23]
code = "E.constexpr"
[cxx26]
mode = "constexpr"
*/
constexpr int f(int n) try {
  if (n > 0)
    throw 2; // cf-fail
  return 0;
} catch (int d) { return n + d; }
static_assert(f(40) == 42); // cf-call
