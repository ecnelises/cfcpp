/* cf-test
purpose = "Retain a returned object with a nontrivial constexpr destructor."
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
constexpr C make() { return {42}; }
constexpr const int &v = make().n;
int main() { return v; }
