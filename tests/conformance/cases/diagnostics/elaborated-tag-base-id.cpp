/* cf-test
purpose = "Search a non-dependent class template specialization."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.type"
*/
template<class T> struct B {
  struct S {};
};
template<class T> struct A : B<int> {
  struct S *s;
};
S *p; // cf-fail
int main() { return 42; }
