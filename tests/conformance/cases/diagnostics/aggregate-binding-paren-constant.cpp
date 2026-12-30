/* cf-test
purpose = "Reject retaining a parenthesized temporary in a constexpr aggregate."
clauses = ["expr.const", "class.temporary"]
mode = "diagnose"
code = "E.constexpr"
*/
struct R {
  const int &n;
};
constexpr R r(42); // cf-fail
int main() { return r.n; }
