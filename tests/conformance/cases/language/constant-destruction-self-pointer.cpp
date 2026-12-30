/* cf-test
purpose = "Preserve the address of the object between construction and hypothetical destruction."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n;
  const X *self;
  constexpr X() : n(42), self(this) {}
  constexpr ~X() {
    if (self == this)
      n = 0;
  }
};
constexpr X x;
int main() { return x.self == &x ? x.n : 1; }
