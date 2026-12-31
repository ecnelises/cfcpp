/* cf-test
purpose = "A new-type-id may name a dependent member template with explicit template."
clauses = ["temp.res", "expr.new"]
mode = "run"
result = 42
*/
struct Val {
  int x = 42;
};
struct X {
  using type = Val;
  template<class T> struct R : Val {
    using type = Val;
  };
  template<class T> using A = Val;
};
template<class T> int f() {
  auto p = new T::template A<int>;
  int v = p->x;
  delete p;
  return v;
}
int main() { return f<X>(); }
