/* cf-test
purpose = "Read the ordinary member of a base during constant destruction."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct B {
  mutable int n;
  int k;
};
struct D : B {
  constexpr ~D() {
    const B &b = *this;
    if (b.k != 42)
      throw 1;
  }
};
constexpr D d{{11, 42}};
int main() { return d.k; }
