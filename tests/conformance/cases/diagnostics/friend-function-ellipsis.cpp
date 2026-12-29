/* cf-test
purpose = "The ellipsis is part of the function signature."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
int f(int, ...);
namespace B {
class X {
  friend int L::f(int); // cf-fail
};
} // namespace B
} // namespace L
int main() { return 42; }
