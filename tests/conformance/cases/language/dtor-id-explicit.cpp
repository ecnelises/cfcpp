/* cf-test
purpose = "Resolve the destructor of an explicit specialization with an incomplete primary."
clauses = ["expr.prim.id.dtor", "temp.expl.spec", "temp.local"]
mode = "run"
result = 42
*/
template<class T> struct S;
template<> struct S<int> {};
S<int> *get() noexcept;
static_assert(noexcept(get()->~S<int>()));
int main() { return 42; }
