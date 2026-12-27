/* cf-test
purpose = "A packed reference member stores an unaligned binding, separate from its referent."
clauses = ["dcl.ref", "class.copy.ctor", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Ref { char n; int &ref; };
#pragma pack(pop)
static_assert(sizeof(Ref) == 9);
constexpr int update() {
  int x = 40;
  Ref a{2, x};
  Ref b = a;
  b.ref += b.n;
  return a.ref;
}
static_assert(update() == 42);
int main() { return update(); }
