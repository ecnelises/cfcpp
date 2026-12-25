/* cf-test
purpose = "Relocations to internal objects in a structural constant argument remain local."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-structural.cc"]
*/
static int value;
struct Ref { int *p; };
template<Ref R> int read() { return *R.p; }
int own() { value = 12; return read<Ref{&value}>(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}
