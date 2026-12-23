/* cf-test
purpose = "Preserve class alias deduction in an aggregate deduction candidate"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  using Element = T;
  Element x;
  Element y;
};
int main() {
  S s{20, 22};
  return s.x + s.y;
}
