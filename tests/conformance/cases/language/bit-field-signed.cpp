/* cf-test
purpose = "A negative field is sign-extended without modifying its neighbor."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct S {
  int x : 5;
  unsigned y : 6;
};
int main() {
  S s{-7, 49};
  return s.x + s.y;
}
