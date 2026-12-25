/* cf-test
purpose = "An implicit copy takes a mutable reference if a member only has a non-const copy with defaults."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Part {
  int value;
  Part() : value(0) {}
  Part(Part& x, int n = 21) : value(n) { x.value = n; }
};
struct Row { Part part; };
int main() {
  Row a{};
  Row b = a;
  return a.part.value + b.part.value;
}
