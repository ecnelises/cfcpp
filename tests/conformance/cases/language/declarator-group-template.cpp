/* cf-test
purpose = "Find the initializer after a nested alias template-id."
clauses = ["dcl.ambig.res"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct B {
  A a;
};
struct C {
  B b;
};
template<class> using X = A;
int main() {
  C obj(B(X<int>{42}));
  return obj.b.a.n;
}
