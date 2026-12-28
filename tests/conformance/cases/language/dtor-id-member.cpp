/* cf-test
purpose = "Find the injected name of a nested class template."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual", "temp.local"]
mode = "run"
result = 42
*/
struct S {
  template<class T> struct B {};
};
S::B<int> *get() noexcept;
static_assert(noexcept(get()->~B<int>()));
int main() { return 42; }
