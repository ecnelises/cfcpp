/* cf-test
purpose = "Zero-initialization reaches each unique virtual base once without changing its member pointer during nonvirtual base construction."
clauses = ["dcl.init", "class.base.init", "class.mi", "conv.mem"]
mode = "run"
result = 42
*/
struct S { int n; };
using P = int S::*;
struct Base {
  P p;
  Base() : p(&S::n) {}
};
struct L : virtual Base { P left; };
struct R : virtual Base { P right; };
struct D : L, R { D() = default; };
int main() {
  D obj{};
  S s{42};
  if (obj.left || obj.right || !obj.p)
    return 1;
  return s.*obj.p;
}
