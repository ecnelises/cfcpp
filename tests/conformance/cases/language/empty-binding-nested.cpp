/* cf-test
purpose = "Recover the empty base of a base in the second element of an array."
clauses = ["dcl.ref", "class.derived"]
mode = "run"
result = 42
*/
struct E {};
struct B : E {};
struct D : B {
  int x;
};
constexpr D a[2] = {{{}, 1}, {{}, 42}};
constexpr const B &b = a[1];
constexpr const E &e = b;
static_assert(&e == &a[1]);
int main() { return a[1].x; }
