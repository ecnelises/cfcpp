/* cf-test
purpose = "Reject use of a member from a specialization for a different placeholder type."
clauses = ["temp.deduct.type", "temp.type"]
mode = "diagnose"
code = "E.lookup.member"
*/
template<class, auto> struct S {};
template<class T> struct S<T, 42> {
  int value;
};
int main() { return S<int, 42u>{}.value; } // cf-fail
