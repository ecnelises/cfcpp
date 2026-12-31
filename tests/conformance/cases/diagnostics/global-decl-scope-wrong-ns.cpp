/* cf-test
purpose = "Require a matching parameter type in a named namespace."
clauses = ["class.friend", "dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace N {
int f();
}
struct X {
  friend int ::N::f(long); // cf-fail
};
int main() { return 42; }
