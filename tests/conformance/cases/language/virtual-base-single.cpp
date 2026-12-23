/* cf-test
purpose = "An implicit default constructor initializes a virtual base before member access."
clauses = ["class.mi","class.default.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct D : virtual V {};
int main() {
  D d;
  return d.n;
}
