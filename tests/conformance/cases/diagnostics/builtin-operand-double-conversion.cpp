/* cf-test
purpose = "A built-in operator cannot chain two user-defined conversions."
clauses = ["over.built", "class.conv"]
mode = "diagnose"
code = "E.sema"
*/
struct V {
  operator int() const { return 42; }
};
struct C {
  operator V() const { return {}; }
};
int main() { return +C{}; } // cf-fail
