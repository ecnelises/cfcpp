/* cf-test
purpose = "Check the C++26 pack indexing boundary in a function parameter pack."
clauses = ["temp.variadic"]
[cxx20]
mode = "diagnose"
code = "E.version"
[cxx23]
mode = "diagnose"
code = "E.version"
[cxx26]
clauses = ["temp.variadic", "expr.prim.pack.index"]
mode = "run"
result = 42
*/
template<class... T> constexpr int f(T... x) {
  return x...[1]; // cf-fail
}
int main() { return f(1, 42); }
