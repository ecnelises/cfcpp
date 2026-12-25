/* cf-test
purpose = "In C++26 cfcpp accepts a runtime-undefined return during constant evaluation"
clauses = ["dcl.attr.noreturn", "expr.const"]
mode = "diagnose"
[cxx20]
code = "E.constexpr"
[cxx23]
code = "E.constexpr"
[cxx26]
mode = "constexpr"
*/
[[noreturn]] constexpr int f() {
  return 42; // cf-fail
}
static_assert(f() == 42); // cf-call
