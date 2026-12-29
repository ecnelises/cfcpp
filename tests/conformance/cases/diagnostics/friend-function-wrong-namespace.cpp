/* cf-test
purpose = "Diagnose an undeclared namespace qualifier in a friend."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
int f(int);
}
namespace B {
class X {
  friend int M::f(int); // cf-fail
};
} // namespace B
int main() { return 42; }
