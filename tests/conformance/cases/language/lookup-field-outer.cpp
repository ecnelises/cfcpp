/* cf-test
purpose = "An inherited field hides a global variable with the same name."
clauses = ["class.member.lookup", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
int n = 1;
struct B {
  int n = 42;
};
struct D : B {
  int f() { return n; }
};
int main() {
  D d;
  return d.f();
}
