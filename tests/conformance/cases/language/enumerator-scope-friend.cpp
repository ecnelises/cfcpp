/* cf-test
purpose = "Use a qualified enumerator initializer and return the result from an inline friend."
clauses = ["basic.lookup.qual", "class.friend"]
mode = "run"
result = 42
*/
struct A {
  enum E { X = 40, Y = A::X + 2 };
  friend int f(A) { return Y; }
};
int main() { return f(A{}); }
