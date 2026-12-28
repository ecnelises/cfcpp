/* cf-test
purpose = "A member of the same type as a base constructs its own shared subobject."
clauses = ["class.mi", "class.base.init"]
mode = "run"
result = 42
*/
int n;
struct Root {
  int x;
  Root(int value) : x(value) { ++n; }
};
struct A : virtual Root {
  int y;
  A() : Root(30), y(x) {}
};
struct B : A {
  long long z[2]{};
  B() : Root(7) {}
};
struct Owner : B {
  A a;
  Owner() : Root(12) {}
};
int main() {
  Owner o;
  return n == 2 && o.y == 12 && o.a.y == 30 ? o.x + o.a.x : 1;
}
