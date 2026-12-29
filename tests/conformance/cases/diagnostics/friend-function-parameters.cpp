/* cf-test
purpose = "A conversion between parameter types is insufficient."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
int f(double);
}
namespace B {
class X {
  friend int L::f(int); // cf-fail
};
} // namespace B
int main() { return 42; }
