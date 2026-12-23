/* cf-test
purpose = "Unnamed fields and a zero-width boundary consume no aggregate initializers."
clauses = ["class.bit","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 3, : 2, b : 6;
  unsigned : 0;
  unsigned c : 4;
};
int main() {
  S s{1, 39, 2};
  return s.a + s.b + s.c;
}
