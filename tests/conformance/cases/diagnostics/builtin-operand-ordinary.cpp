/* cf-test
purpose = "Do not extend contextual conversions to ordinary function arguments."
clauses = ["over.match.oper", "over.match.viable"]
mode = "diagnose"
code = "E.overload.none"
*/
struct X {
  explicit operator bool() const { return true; }
};
int f(bool) { return 42; }
int main() { return f(X{}); } // cf-fail
