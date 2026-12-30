/* cf-test
purpose = "Evaluate destruction of a nontrivial base subobject."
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
struct D : C {};
constexpr const int &v = D{{42}}.n;
int main() { return v; }
