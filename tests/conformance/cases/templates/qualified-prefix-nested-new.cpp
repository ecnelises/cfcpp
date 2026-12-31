/* cf-test
purpose = "Both disambiguators are permitted when allocating an object of nested member type."
clauses = ["temp.names", "expr.new"]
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
  auto p = new S::template A<int>::template Inner<long>;
  int v = p->x;
  delete p;
  return v;
}
