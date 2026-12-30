/* cf-test
purpose = "Bind an alias template through the public using-declaration."
clauses = ["expr.prim.id", "namespace.udecl"]
mode = "run"
result = 42
*/
template<class T> using X = decltype(T::x);
struct B {
protected:
  int x;
};
struct A : B {
  using B::x;
};
int main() { return X<A>(42); }
