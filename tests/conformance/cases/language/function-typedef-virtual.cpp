/* cf-test
purpose = "Dispatch a const pure virtual function through a base reference."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int) const;
struct A {
  virtual F f = 0;
};
struct B : A {
  int f(int n) const override { return n; }
};
int main() {
  B b;
  A &a = b;
  return a.f(42);
}
