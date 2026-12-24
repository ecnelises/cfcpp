/* cf-test
purpose = "Two conversions to a class do not make a non-member operator eligible for enum operands."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "diagnose"
code = "E.type.binary"
*/
enum class E { a, b };
struct X {
  X(E) {}
};
bool operator+(X, X) { return true; }
int main() {
  return E::a + E::a; // cf-fail
}
