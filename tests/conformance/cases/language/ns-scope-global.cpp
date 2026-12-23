/* cf-test
purpose = "Keep the canonical target despite an inner namespace of the same name"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace A {
int n = 42;
}
namespace Q = A;
namespace B {
namespace A {
int n = 1;
}
int f() { return Q::n; }
} // namespace B
int main() { return B::f(); }
