/* cf-test
purpose = "Preserve a qualified alias to a nested global namespace"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace A::B {
int x = 42;
}
namespace C {
namespace A {
int x = 1;
}
namespace T = ::A::B;
} // namespace C
int main() { return C::T::x; }
