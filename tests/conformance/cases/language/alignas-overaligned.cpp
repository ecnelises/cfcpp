/* cf-test
purpose = "Support over-aligned types up to 4096 bytes for global, local, array, member, and dynamic storage across VM and native targets."
clauses = ["dcl.align", "basic.align", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdint>
struct alignas(64) CacheLine {
  int x;
};
struct alignas(256) PageBlock {
  int v;
};
struct Holder {
  char pad;
  CacheLine line;
};
static_assert(alignof(CacheLine) == 64);
static_assert(sizeof(CacheLine) == 64);
static_assert(alignof(PageBlock) == 256);
static_assert(sizeof(PageBlock) == 256);
static_assert(alignof(Holder) == 64);
static_assert(sizeof(Holder) == 128);
CacheLine global_line{10};
PageBlock global_page{12};
static bool aligned(const void *p, std::uintptr_t a) {
  return (reinterpret_cast<std::uintptr_t>(p) % a) == 0;
}
int main() {
  CacheLine local_line{20};
  CacheLine arr[2] = {{1}, {2}};
  PageBlock local_page{3};
  Holder h{'a', {4}};
  auto *dyn = new CacheLine{5};
  bool ok = aligned(&global_line, 64) && aligned(&global_page, 256) &&
            aligned(&local_line, 64) && aligned(&arr[0], 64) &&
            aligned(&arr[1], 64) && aligned(&local_page, 256) &&
            aligned(&h, 64) && aligned(&h.line, 64) && aligned(dyn, 64);
  int res = global_line.x + global_page.v + local_line.x;
  delete dyn;
  return ok && arr[0].x == 1 && arr[1].x == 2 && local_page.v == 3 &&
                 h.line.x == 4
             ? res
             : 1;
}
