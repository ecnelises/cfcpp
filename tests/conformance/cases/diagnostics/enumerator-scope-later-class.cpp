/* cf-test
purpose = "Reject a later member enumerator in an earlier initializer."
clauses = ["basic.lookup.qual", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct S {
  enum E { A = 40, B = S::C + 2, C = 1 }; // cf-fail
};
int main() { return S::B; }
