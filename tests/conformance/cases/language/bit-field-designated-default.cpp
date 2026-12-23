/* cf-test
purpose = "A designated initializer preserves the default value of an earlier enum field."
clauses = ["class.bit","dcl.init.aggr"]
mode = "run"
result = 42
*/
enum class Kind : unsigned { A = 0, B = 1 };
struct S {
  Kind k : 2 = Kind::B;
  unsigned x : 6;
};
int main() {
  S s{.x = 41};
  return int(s.k) + s.x;
}
