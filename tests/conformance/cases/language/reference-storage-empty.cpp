/* cf-test
purpose = "Preserve identity for a potentially overlapping empty subobject."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
struct E {};
struct S {
  int x;
  [[no_unique_address]] E e;
};
constexpr S s{42};
constexpr const E &e = s.e;
static_assert(&e == &s.e);
int main() { return s.x; }
