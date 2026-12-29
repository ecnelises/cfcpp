/* cf-test
purpose = "Reject a friend template in a local class."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
int main() {
  struct X {
    template<class U> friend int f(U); // cf-fail
  };
  return 42;
}
