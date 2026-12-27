/* cf-test
purpose = "Clear an owner before a foreign call and recover the pointer type from traits or an explicit argument."
clauses = ["out.ptr"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <memory>
struct Handle {
  int *p = nullptr;
  Handle() = default;
  explicit Handle(int *v) : p(v) {}
  int *get() { return p; }
  int *release() { return std::exchange(p, nullptr); }
};
struct Foreign : Handle {
  void reset(int *v = nullptr) { p = v; }
};
template <> struct std::pointer_traits<Foreign> { using element_type = int; };
int main() {
  int a = 20, b = 22;
  Foreign f;
  f.p = &a;
  {
    auto out = std::out_ptr(f);
    int **p = out;
    if (f.p || *p) return 1;
    *p = &b;
  }
  if (f.p != &b) return 2;
  Handle h(&b);
  {
    auto out = std::out_ptr<int *>(h);
    if (h.p) return 3;
    int **p = out;
    *p = &a;
  }
  {
    auto inout = std::inout_ptr<int *>(h);
    int **p = inout;
    if (*p != &a) return 4;
  }
  return *h.p + *f.p;
}
