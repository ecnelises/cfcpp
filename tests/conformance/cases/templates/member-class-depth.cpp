/* cf-test
purpose = "Keep enclosing type bindings through two levels of delayed member definitions."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct A {
  using type = T;
  struct B { struct C { type n; }; };
};
int main() { A<int>::B::C c{42}; return c.n; }
