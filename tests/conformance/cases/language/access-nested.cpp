/* cf-test
purpose = "A nested class may read private members through an enclosing class object."
clauses = ["class.access.nest"]
mode = "run"
result = 42
*/
class X {
  int n = 42;

public:
  struct Nested {
    int f(X &x) { return x.n; }
  };
};
int main() {
  X x;
  X::Nested p;
  return p.f(x);
}
