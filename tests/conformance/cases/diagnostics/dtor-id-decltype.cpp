/* cf-test
purpose = "A qualified destructor call cannot end in a decltype specifier."
clauses = ["expr.prim.id.dtor", "expr.prim.id.qual"]
mode = "diagnose"
code = "E.dtor.type"
*/
struct A {};
A *get() noexcept;
static_assert(noexcept(get()->A::~decltype(A{})())); // cf-fail
int main() { return 42; }
