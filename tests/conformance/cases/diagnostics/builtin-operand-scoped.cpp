/* cf-test
purpose = "Reject unary plus through a scoped enumeration."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
enum class E { v = 42 };
struct C {
  operator E() const { return E::v; }
};
int main() { return +C{}; } // cf-fail
