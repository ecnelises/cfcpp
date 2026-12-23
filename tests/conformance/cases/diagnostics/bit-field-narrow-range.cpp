/* cf-test
purpose = "A nine-bit unsigned field cannot be list-initialized into an unsigned char without narrowing."
clauses = ["class.bit","dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
struct S {
  unsigned n : 9;
};
int main() {
  S s{42};
  unsigned char c{s.n}; // cf-fail
  return c;
}
