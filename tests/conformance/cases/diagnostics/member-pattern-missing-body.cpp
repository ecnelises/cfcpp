/* cf-test
purpose = "Reject an out-of-line member declaration without a definition."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S; // cf-fail
int main() { return 42; }
