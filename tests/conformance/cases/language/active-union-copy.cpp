/* cf-test
purpose = "A trivial copy creates the same active member in independent storage"
clauses = ["class.union","basic.life","class.copy.ctor"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
int main() {
  U u{.b = 42};
  U v = u;
  u.a = 0;
  return v.b;
}
