/* cf-test
purpose = "Select a global enum hidden by a namespace class."
clauses = ["dcl.type.elab", "basic.lookup.qual"]
mode = "run"
result = 42
*/
enum E { v = 42 };
namespace A {
struct E {};
enum ::E e = ::v;
} // namespace A
int main() { return int(A::e); }
