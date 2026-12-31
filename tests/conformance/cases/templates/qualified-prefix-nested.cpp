/* cf-test
purpose = "Deal with a template disambiguator on each component of a nested template-id."
clauses = ["temp.names", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
struct S {
  template<class> struct A {
    template<class> struct Inner {
      int x = 42;
    };
  };
};
int main() {
  S::template A<int>::template Inner<long> v;
  return v.x;
}
