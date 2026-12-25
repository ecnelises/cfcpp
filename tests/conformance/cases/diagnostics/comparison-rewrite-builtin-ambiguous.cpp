/* cf-test
purpose = "Ambiguity between a defaulted member operator== and a built-in comparison reached via conversion functions."
clauses = ["over.match.oper", "over.built"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct S {
  int v;
  S(int x) : v(x) {}
  operator int() const { return v; }
  bool operator==(const S &) const = default;
};
int f(S s) { return s == 5; } // cf-fail
