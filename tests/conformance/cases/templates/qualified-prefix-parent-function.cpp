/* cf-test
purpose = "Parse a qualified type through two class scopes at template definition and instantiation."
clauses = ["temp.names", "temp.res"]
mode = "run"
result = 42
*/
struct P {
  struct S {
    template<class> struct A {
      int x = 42;
    };
  };
};
template<class> int g() {
  P::S::template A<int> v;
  return v.x;
}
int main() { return g<int>(); }
