/* cf-test
purpose = "Reject an earlier function declaration after a self-referential class acquires a reflection."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
struct A;
void f(A *); // cf-fail
using I = decltype(^^::);
struct A {
  int n;
  A *next;
  I v;
};
int main() { return 42; }
