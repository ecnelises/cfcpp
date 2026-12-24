/* cf-test
purpose = "Diagnose a static and a non-static member found by lookup."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  static inline int _ = 1;
  int _;
};
int main() { return X::_; } // cf-fail
