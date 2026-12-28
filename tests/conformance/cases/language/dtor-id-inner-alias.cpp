/* cf-test
purpose = "Find a member alias template when looking up a destructor name."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual", "temp.alias"]
mode = "run"
result = 42
*/
struct S {
  template<class U> using Self = S;
};
S *p() noexcept;
static_assert(noexcept(p()->~Self<int>()));
int main() { return 42; }
