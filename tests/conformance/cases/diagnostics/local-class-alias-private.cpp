/* cf-test
purpose = "Reject use of a private type alias through a local class."
clauses = ["basic.lookup.qual", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
int main() {
  class A { using type = int; };
  A::type n = 42; // cf-fail
  return n;
}
