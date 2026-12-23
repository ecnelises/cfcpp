/* cf-test
purpose = "An empty function argument list remains part of a variable template pattern"
clauses = ["temp.spec.partial","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec","temp.deduct.type"]
*/
template <class T> constexpr bool ok = false;
template <class R> constexpr bool ok<R()> = true;
static_assert(ok<int()>);
int main() { return 42; }
