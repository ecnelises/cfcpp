/* cf-test
purpose = "Reject an array end even when the next member exists at that address."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct D {
  int a[2];
  int after;
};
constexpr D d{{31, 41}, 42};
constexpr const int &r = d.a[2]; // cf-fail
int main() { return 0; }
