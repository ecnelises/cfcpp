/* cf-test
purpose = "A value converted to the underlying type explicitly initializes a narrow field without implicit narrowing."
clauses = ["class.bit","dcl.init.list"]
mode = "run"
result = 42
*/
struct S {
  unsigned char n : 6;
  unsigned rest : 4;
};
int main() {
  S s{static_cast<unsigned char>(40), 2};
  return s.n + s.rest;
}
