/* cf-test
purpose = "An enumerated operand can still use a declared operator."
clauses = ["over.built"]
mode = "run"
result = 42
*/
enum E { a, b };
E &operator++(E &e) { return e = b; }
int main() {
  E e = a;
  return ++e == b ? 42 : 0;
}
