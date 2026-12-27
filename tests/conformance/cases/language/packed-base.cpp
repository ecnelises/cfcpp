/* cf-test
purpose = "Packing changes alignment of a base without changing its internal layout."
clauses = ["class.derived", "conv.ptr", "cpp.pragma"]
mode = "run"
result = 42
*/
struct A { char tag; };
struct B { int n; };
#pragma pack(push, 1)
struct D : A, B { int tail; };
#pragma pack(pop)
static_assert(sizeof(D) == 9 && alignof(D) == 1);
constexpr int test() {
  D d{{2}, {30}, 10};
  B *p = &d;
  return p->n + d.tail + d.tag;
}
static_assert(test() == 42);
int main() { return test(); }
