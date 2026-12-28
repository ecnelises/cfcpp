/* cf-test
purpose = "Check the C++26 pack indexing boundary in a constant alias template argument."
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
template<int V> struct Info {
  static constexpr int n = V;
};
template<int... N> using Wrap = Info<N...[0]>; // cf-fail

int main() { return Wrap<42>::n; }
