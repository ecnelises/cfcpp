/* cf-test
purpose = "Use global qualification in an alias defined inside a nested scope"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace A {
int n = 42;
}
namespace B {
namespace A {
int n = 1;
}
namespace Q = ::A;
int f() { return Q::n; }
} // namespace B
int main() { return B::f(); }
