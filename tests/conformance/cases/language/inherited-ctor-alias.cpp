/* cf-test
purpose = "Initialize members after a constructor inherited through a type alias."
clauses = ["class.inhctor.init", "namespace.udecl", "class.qual"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  constexpr Base(int a, int b = 2) noexcept : n(a + b) {}
};
class Derived : public Base {
  using Parent = Base;
  using Parent::Parent;

public:
  int result = n + 1;
};
static_assert(Derived(39).result == 42);
static_assert(noexcept(Derived(0)));
int main() {
  Derived d = 39;
  return d.result;
}
