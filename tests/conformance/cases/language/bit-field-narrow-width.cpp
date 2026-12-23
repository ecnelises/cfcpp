/* cf-test
purpose = "A six-bit unsigned value fits in an unsigned char even when its declared type is wider."
clauses = ["class.bit","dcl.init.list"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  unsigned n : 6;
};
int main() {
  S s{42};
  unsigned char c{s.n};
  return c;
}
