// The provider owns all concrete classes. The other compiler must call
// through the inherited destructor slot, even for an Offset pointer.
#ifdef PROVIDER
#include <new>
#endif

namespace sample {
struct First {
  virtual int front() const = 0;
};
struct Side {
  virtual int before() const = 0;
  virtual ~Side() {}
  virtual int after() const = 0;
};
struct Offset : First, Side {
  ~Offset() override {}
  virtual int last() const = 0;
};
using Action = int (*)(Offset *, int);
} // namespace sample

#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif
extern "C" API int exercise(sample::Action);

#ifdef PROVIDER
namespace sample {
static int trace;
static void *address;
static decltype(sizeof(0)) bytes;
struct Product : Offset {
  int n = 17;
  int front() const override { return n; }
  int before() const override { return 10; }
  int after() const override { return 11; }
  int last() const override { return 4; }
  ~Product() override { trace = trace * 10 + (this == address ? 4 : 9); }
  static void operator delete(void *p, decltype(sizeof(0)) size) noexcept {
    trace = trace * 10 + (p == address && size == bytes ? 2 : 9);
    ::operator delete(p);
  }
};
struct Member {
  ~Member() { trace = trace * 10 + 3; }
};
// Implicit final overrider, inherited sized delete and a larger object.
struct Extended : Product {
  Member member;
  int more[5];
};
} // namespace sample

extern "C" API int exercise(sample::Action action) {
  using namespace sample;
  for (int i = 0; i < 8; ++i) {
    int mode = i % 4;
    Product *p = i < 4 ? new Product : static_cast<Product *>(new Extended);
    trace = 0;
    address = p;
    bytes = i < 4 ? sizeof(Product) : sizeof(Extended);
    if (action(p, mode) != 42)
      return 10 + i;
    int expected = i < 4 ? 4 : 34;
    if (mode < 2)
      expected = expected * 10 + 2;
    if (trace != expected)
      return 20 + i;
    if (mode == 2)
      ::operator delete(address);
  }
  return 42;
}
#else
namespace sample {
int act(Offset *whole, int mode) {
  Side *side = whole;
  if (static_cast<void *>(whole) == static_cast<void *>(side))
    return 1;
  int result = whole->front() + side->before() + side->after() + whole->last();
  if (mode == 0)
    delete side;
  else if (mode == 1)
    delete whole;
  else if (mode == 2)
    side->~Side();
  else
    ::delete side;
  return result;
}
} // namespace sample
int main() { return exercise(sample::act); }
#endif
