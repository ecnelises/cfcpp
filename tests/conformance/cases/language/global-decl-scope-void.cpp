/* cf-test
purpose = "Grant access to a global void function."
clauses = ["class.friend", "dcl.meaning"]
mode = "run"
result = 42
*/
void f();
class B {
  friend void ::f();
  static constexpr int v = 42;
};
int x;
void f() { x = B::v; }
int main() {
  f();
  return x;
}
