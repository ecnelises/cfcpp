/* cf-test
purpose = "Reject class qualification alone for an enumerator of an enum class."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct S {
  enum class E : int { A = 40, B = S::A + 2 }; // cf-fail
};
int main() { return int(S::E::B); }
