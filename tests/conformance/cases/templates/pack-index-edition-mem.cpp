/* cf-test
purpose = "Check the C++26 pack indexing boundary in a static member initializer."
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
template<int... N> struct Box {
  static constexpr int n = N...[1]; // cf-fail
};
int main() { return Box<0, 42>::n; }
