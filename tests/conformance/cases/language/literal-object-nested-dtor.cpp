/* cf-test
purpose = "Permit a subobject with a constexpr destructor."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  struct Y {
    int n = 42;
    constexpr ~Y() {}
  } y;
};
constexpr X v = {};
int main() { return v.y.n; }
