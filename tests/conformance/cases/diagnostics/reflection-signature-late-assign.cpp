/* cf-test
purpose = "A later field affects the signature of a deleted assignment."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
struct X {
  X &operator=(const X &) = delete; // cf-fail
  I v;
};
int main() { return sizeof(X) ? 42 : 1; }
