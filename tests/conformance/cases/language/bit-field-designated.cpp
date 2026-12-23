/* cf-test
purpose = "Unmentioned aggregate fields are value-initialized before a designated member."
clauses = ["class.bit","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 3;
  unsigned y : 6;
};
int main() {
  S s{.y = 42};
  return s.x + s.y;
}
