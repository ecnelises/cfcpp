/* cf-test
purpose = "Check the implicit destructor of a nested member."
clauses = ["class.temporary", "dcl.constexpr"]
mode = "run"
result = 42
*/
void outside() {}
struct C {
  int n;
  constexpr ~C() {
    if (n != 42)
      outside();
  }
};
struct A {
  C x;
};
constexpr const int &v = A{{42}}.x.n;
int main() { return v; }
