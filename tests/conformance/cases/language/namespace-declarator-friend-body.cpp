/* cf-test
purpose = "A class alias can describe the argument of a qualified friend."
clauses = ["basic.lookup.unqual", "class.friend"]
mode = "run"
result = 42
*/
namespace A {
int f(int);
}
struct B {
  using X = int;
  friend int A::f(X);
};
int A::f(int i) { return i; }
int main() { return A::f(42); }
