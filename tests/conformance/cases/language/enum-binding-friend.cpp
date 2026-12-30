/* cf-test
purpose = "Read an unscoped enumerator from a nonmember friend."
clauses = ["class.access", "class.friend"]
mode = "run"
result = 42
*/
struct A {
private:
  enum E { v = 42 };
  friend int f(A);
};
int f(A) { return A::v; }
int main() { return f(A{}); }
