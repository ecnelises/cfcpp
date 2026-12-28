/* cf-test
purpose = "Take the address of a nonthrowing specialization of an imported forward declaration."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_address.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_address;
int (*p)(int) noexcept = &f<int>;
template<class U> int f(U n) noexcept { return n; }
static_assert(noexcept(f(42)));
int main() { return p(42); }
