/* cf-test
purpose = "Discard an ambiguous member lookup when an outer alias identifies the receiver."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct L {
  using A = int;
};
struct R {
  using A = long;
};
struct S : L, R {};
using A = S;
S *p() noexcept;
static_assert(noexcept(p()->~A()));
int main() { return 42; }
