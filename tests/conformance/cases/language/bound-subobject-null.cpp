/* cf-test
purpose = "Preserve null across the derived-to-base pointer conversion."
clauses = ["expr.const", "conv.ptr"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  int extra;
};
D d{{40}, 2};
constexpr D *p = nullptr;
constexpr B *q = p;
int main() { return !q ? 42 : 0; }
