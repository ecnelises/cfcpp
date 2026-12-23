/* cf-test
purpose = "An expression followed by a comma inside a conversion cannot declare a parameter"
clauses = ["dcl.ambig.res","dcl.fct"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int n;
  A(int i, int j) : n(i + j) {}
};
struct B {
  int n;
  B(A x) : n(x.n) {}
};
int main() {
  int v = 40;
  B b(A(v, 2));
  return b.n;
}
