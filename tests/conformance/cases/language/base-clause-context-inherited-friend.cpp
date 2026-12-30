/* cf-test
purpose = "Name an inherited class through a private base of the grantor."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
struct B {};
class X : B {
  friend struct C;
};
struct C : X::B {
  int n = 42;
};
int main() { return C{}.n; }
