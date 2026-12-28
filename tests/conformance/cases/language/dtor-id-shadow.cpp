/* cf-test
purpose = "An injected template can identify the object despite an unrelated outer template."
clauses = ["expr.prim.id.dtor", "temp.local", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace foo {
template<class T> struct X {};
} // namespace foo
template<class T> struct X {};
foo::X<int> *get() noexcept;
static_assert(noexcept(get()->~X<int>()));
int main() { return 42; }
