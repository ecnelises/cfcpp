/* cf-test
purpose = "Reject an unknown namespace in a qualified friend declaration."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace B {
class X {
  template<class U> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
