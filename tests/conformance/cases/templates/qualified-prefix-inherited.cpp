/* cf-test
purpose = "Look up a disambiguated class template inherited from an ordinary base class."
clauses = ["temp.names", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Base {
  template<class> struct A {
    int x = 42;
  };
};
struct S : Base {};
int main() {
  S::template A<int> v;
  return v.x;
}
