/* cf-test
purpose = "A deleted copy constructor still needs an immediate signature when a later field holds a reflection."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
struct X {
  X(const X &) = delete; // cf-fail
  I v;
};
int main() { return sizeof(X) ? 42 : 1; }
