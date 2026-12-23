/* cf-test
purpose = "A field can be read after assignment when its neighbor has never been initialized."
clauses = ["class.bit","basic.indet"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 5;
  unsigned y : 6;
};
int main() {
  S s;
  s.y = 42;
  return s.y;
}
