/* cf-test
purpose = "Deduce function type parameters inside a partial variable template specialization"
clauses = ["temp.spec.partial","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec","temp.deduct.type"]
*/
template <class T> constexpr bool ok = false;
template <class R, class... A> constexpr bool ok<R(A...)> = true;
static_assert(ok<int(int)>);
int main() { return 42; }
