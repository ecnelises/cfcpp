/* cf-test
purpose = "Check the C++26 pack indexing boundary in a non-type argument pack."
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
template<int... N> constexpr int f() {
  return N...[1]; // cf-fail
}
int main() { return f<1, 42>(); }
