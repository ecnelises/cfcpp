/* cf-test
purpose = "Check the C++26 pack indexing boundary in a dependent class template argument."
clauses = ["temp.variadic"]
[cxx20]
mode = "diagnose"
code = "E.version"
[cxx23]
mode = "diagnose"
code = "E.version"
[cxx26]
clauses = ["temp.variadic", "dcl.type.pack.index"]
mode = "run"
result = 42
*/
template<class T> struct Info {
  static constexpr int n = sizeof(T);
};
template<class... T> using Wrap = Info<T...[0]>; // cf-fail

int main() { return 38 + Wrap<int>::n; }
