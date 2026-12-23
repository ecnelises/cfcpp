/* cf-test
purpose = "Inspect the common initial sequence of two standard-layout structs"
clauses = ["class.union","basic.life","class.mem"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int x;
  int y;
};
struct B {
  int i;
  float j;
};
union V {
  A a;
  B b;
};
int main() {
  V v{{42, 1}};
  return v.b.i;
}
