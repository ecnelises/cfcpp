/* cf-test
purpose = "Reject an invalid underlying type after substitution."
clauses = ["stmt.label", "temp.inst"]
mode = "diagnose"
code = "E.enum.base"
*/
template<class T> int f() {
  enum : T { A = 42 }; // cf-fail
  return A;
}
int main() { return f<float>(); }
