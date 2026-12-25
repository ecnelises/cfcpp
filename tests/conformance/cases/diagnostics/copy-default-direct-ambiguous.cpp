/* cf-test
purpose = "A constructor without a trailing default cannot win a tie just because it has fewer parameters."
clauses = ["over.match.best", "class.copy.ctor"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  X() = default;
  X(const X&) {}
  X(const X&, int = 2) {}
};
int main() {
  X a;
  X b(a); // cf-fail
}
