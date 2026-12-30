/* cf-test
purpose = "Reach an inherited conversion through a shared virtual base."
clauses = ["over.built", "class.conv.fct"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
  operator int() const { return n; }
};
struct L : virtual A {};
struct R : virtual A {};
struct C : L, R {};
int main() {
  C c;
  return +c;
}
