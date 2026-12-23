/* cf-test
purpose = "A fixed scoped enum bit-field round trips its enumerator."
clauses = ["class.bit","dcl.enum"]
mode = "run"
result = 42
*/
enum class Flag : unsigned { one = 1, two = 2 };
struct S {
  Flag f : 2;
  int x : 7;
};
int main() {
  S s{Flag::two, 40};
  return int(s.f) + s.x;
}
