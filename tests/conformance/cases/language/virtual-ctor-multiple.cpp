/* cf-test
purpose = "Order two shared bases by their first occurrence in the most-derived class."
clauses = ["class.mi", "class.base.init"]
mode = "run"
result = 42
*/
int n;
struct A {
  int x;
  A(int i) : x(i) { n = n * 10 + 1; }
};
struct B {
  int y;
  B(int i) : y(i) { n = n * 10 + 2; }
};
struct Arm : virtual A, virtual B {
  int z;
  Arm(int k) : A(k), B(k), z(x + y) {}
};
struct Whole : virtual B, Arm {
  int extra[3]{};
  Whole() : B(11), A(17), Arm(6) {}
};
int main() {
  Arm a(7);
  Whole b;
  if (n != 1221 || b.x != 17 || b.y != 11)
    return 1;
  return a.z + b.z;
}
