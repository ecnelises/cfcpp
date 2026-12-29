/* cf-test
purpose = "A type template argument inside a default inherits the complete-class context."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
cxx20 = { mode = "diagnose", code = "E.template.incomplete" }
cxx23 = { mode = "run", result = 42 }
cxx26 = { mode = "run", result = 42 }
*/
template<class T, class U> struct Box {
  using P = T;
};
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = typename Box<typename X<int>::P, int>::P> // cf-fail
  static int f() {
    return sizeof(U) + 38;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
