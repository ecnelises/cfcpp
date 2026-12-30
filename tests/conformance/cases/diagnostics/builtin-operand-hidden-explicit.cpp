/* cf-test
purpose = "A hidden base conversion cannot replace an explicit derived conversion."
clauses = ["over.built", "class.conv.fct"]
mode = "diagnose"
code = "E.sema"
*/
struct A {
  operator int() const { return 42; }
};
struct B : A {
  explicit operator int() const { return 0; }
};
int main() { return +B{}; } // cf-fail
