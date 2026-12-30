/* cf-test
purpose = "Use an inherited enumerator from a friend of the derived class."
clauses = ["class.access", "class.friend"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct B : A {
  friend struct F;
};
struct F {
  static int f() { return B::v; }
};
int main() { return F::f(); }
