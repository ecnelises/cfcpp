/* cf-test
purpose = "Preserve a null pointer during conversion to an empty base."
clauses = ["dcl.ref", "conv.ptr"]
mode = "run"
result = 42
*/
struct E {};
struct D : E {
  int x;
};
constexpr D *p = nullptr;
constexpr E *e = p;
static_assert(e == nullptr);
int main() { return !e ? 42 : 1; }
