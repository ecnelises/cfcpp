/* cf-test
purpose = "An rvalue reference followed by a defaulted parameter supplies the move constructor for a member."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Part {
  int value;
  Part() : value(3) {}
  Part(Part&& x, int factor = 14) : value(x.value * factor) { x.value = 0; }
};
struct Box { Part part; };
int main() {
  Box a{};
  Box b = static_cast<Box&&>(a);
  return a.part.value + b.part.value;
}
