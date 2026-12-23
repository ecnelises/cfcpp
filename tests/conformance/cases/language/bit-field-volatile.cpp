/* cf-test
purpose = "Volatile fields preserve adjacent bits on assignment."
clauses = ["class.bit","dcl.type.cv"]
mode = "run"
result = 42
*/
struct S {
  volatile unsigned x : 4;
  volatile unsigned y : 6;
};
int main() {
  S s{};
  s.x = 2;
  s.y = 40;
  unsigned x = s.x;
  unsigned y = s.y;
  return x + y;
}
