/* cf-test
purpose = "Reject a mutable base field read in hypothetical destruction."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  mutable int n;
  int k;
};
struct D : B {
  constexpr ~D() {
    const B &b = *this;
    if (b.n != 11) // cf-fail
      throw 1;
  }
};
constexpr D d{{11, 42}};
int main() { return d.k; }
