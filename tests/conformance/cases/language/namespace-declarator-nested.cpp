/* cf-test
purpose = "Find a type in the parent of the target namespace."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace A {
struct X {
  int v;
};
namespace B {
int read(X);
}
} // namespace A
int A::B::read(X x) { return x.v; }
int main() { return A::B::read({42}); }
