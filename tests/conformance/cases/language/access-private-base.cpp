/* cf-test
purpose = "A member can convert its own class to a privately inherited base."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
};
class B : A {
public:
  A &self() { return *this; }
};
int main() {
  B b;
  return b.self().n;
}
