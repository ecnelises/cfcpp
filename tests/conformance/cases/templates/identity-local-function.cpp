/* cf-test
purpose = "A function pointer argument identifies a translation-unit-local function."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-function.cc"]
*/
template<int (*F)()> int call() { return F(); }
static int f() { return 12; }
int own() { return call<&f>(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}
