/* cf-test
purpose = "The lexical alias can identify the class when the member template takes two arguments."
clauses = ["basic.lookup.qual", "expr.prim.id.dtor", "temp.alias"]
mode = "run"
result = 42
*/
struct S {
  template<class, class> using Self = S;
};
template<class> using Self = S;
S *get() noexcept;
static_assert(noexcept(get()->~Self<int>()));
int main() { return 42; }
