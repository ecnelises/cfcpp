/* cf-test
purpose = "Grant friendship to the same qualified namespace function."
clauses = ["basic.lookup.unqual", "class.friend"]
mode = "run"
result = 42
*/
namespace A {
int f(int);
}
struct B {
  friend int A::f(int);
};
int A::f(int i) { return i; }
int main() { return A::f(42); }
