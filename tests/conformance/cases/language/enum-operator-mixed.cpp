/* cf-test
purpose = "Keep a non-member operator eligible when just the second parameter matches an enum operand."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
enum class E { a, b };
struct X {
  X(E) {}
};
int operator+(X, const E &) { return 42; }
int main() { return E::a + E::b; }
