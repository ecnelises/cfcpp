/* cf-test
purpose = "Returning a derived object by value preserves its own base storage."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct A : virtual V {};
struct D : A {
  int k;
};
D make() {
  D x;
  x.n = 42;
  return x;
}
int main() {
  D d = make();
  return d.n;
}
