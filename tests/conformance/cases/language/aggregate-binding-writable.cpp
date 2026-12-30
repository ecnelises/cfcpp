/* cf-test
purpose = "Modify a non-const temporary through an rvalue reference member."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
struct A {
  int &&x;
};
A a{41};
int main() {
  ++a.x;
  return a.x;
}
