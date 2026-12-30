/* cf-test
purpose = "Hide a base conversion with the same conversion target."
clauses = ["over.built", "class.conv.fct"]
mode = "run"
result = 42
*/
struct B {
  operator int() const { return 0; }
};
struct C : B {
  operator int() const { return 42; }
};
int main() { return +C{}; }
