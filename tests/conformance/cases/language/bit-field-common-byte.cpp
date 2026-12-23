/* cf-test
purpose = "A matched field that extends into a second byte remains part of the common initial sequence."
clauses = ["class.bit","class.mem","class.union"]
mode = "run"
result = 42
*/
struct A {
  unsigned a : 3, b : 7, c : 4;
};
struct B {
  unsigned x : 3, y : 7, z : 3;
};
union Both {
  A a;
  B b;
};
int main() {
  Both u{{2, 40, 9}};
  return u.b.x + u.b.y;
}
