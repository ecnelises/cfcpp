/* cf-test
purpose = "The C++20 draft lacks the width exception for list-initialization from a bit-field."
clauses = ["class.bit","dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
years = [20]
*/
struct S {
  unsigned n : 6;
};
int main() {
  S s{42};
  unsigned char c{s.n}; // cf-fail
  return c;
}
