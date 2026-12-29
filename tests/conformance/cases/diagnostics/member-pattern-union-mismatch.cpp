/* cf-test
purpose = "Reject a union definition following a struct declaration."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  struct S;
};
template<class U> union X<U>::S { // cf-fail
  U n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
