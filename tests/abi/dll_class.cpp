// The forward declaration and the class definition can be in
// different headers. The importer uses the provider's storage.
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif

namespace service {
struct API Counter;
struct Counter {
  explicit Counter(int v);
  ~Counter();
  int add(int n) { return value += n * factor + bias; }
  int get() const { return value; }
  static int active;
  static inline int bias = 3;
  static constexpr int factor = 2;

private:
  int value;
};

class API Scale {
public:
  explicit Scale(int i) : n(i) {}
  int apply(int x) const;

private:
  int n;
};

struct Guard {
  API Guard();
  API ~Guard();
};
API inline int step(int n) {
  static int value = 0;
  return value += n;
}
API constexpr int triple(int n) { return n * 3; }
API int next();
API int assigned(int);
API const int *factor_address();
API int *bias_address();
} // namespace service

#ifdef PROVIDER
namespace service {
int Counter::active = 0;
Counter::Counter(int v) : value(v) { ++active; }
Counter::~Counter() { --active; }
int Scale::apply(int x) const { return n * x; }
Guard::Guard() { Counter::active += 10; }
Guard::~Guard() { Counter::active -= 10; }
int next() { return step(1); }
int assigned(int n) {
  // The class export and an explicit call in this unit must share
  // the definition of the implicit operator.
  Scale s(0);
  Scale source(n);
  Scale &(Scale::*copy)(const Scale &) = &Scale::operator=;
  return (s.*copy)(source).apply(2);
}
const int *factor_address() { return &Counter::factor; }
int *bias_address() { return &Counter::bias; }
} // namespace service
#else
static_assert(service::triple(14) == 42);
static_assert(service::Counter::factor == 2);
int (*func)(int) = service::triple;
const int *factor = &service::Counter::factor;

int main() {
  using service::Counter;
  if (Counter::active != 0 || Counter::bias != 3)
    return 1;
  if (factor != service::factor_address() || *factor != 2 ||
      &Counter::bias != service::bias_address())
    return 2;
  {
    Counter c(7);
    service::Guard g;
    if (Counter::active != 11 || c.add(4) != 18)
      return 3;
    Counter::bias = 1;
    if (c.add(2) != 23 || c.get() != 23)
      return 4;
    service::Scale scale(2);
    if (scale.apply(21) != 42)
      return 5;
    if (service::assigned(21) != 42)
      return 10;
    // Exercise both imported assignments on the Microsoft ABI.
    using S = service::Scale;
    using Copy = S &(S::*)(const S &);
    using Move = S &(S::*)(S &&);
    Copy copy = static_cast<Copy>(&S::operator=);
    Move move = static_cast<Move>(&S::operator=);
    S other(7);
    if (&(other.*copy)(scale) != &other || other.apply(5) != 10)
      return 8;
    if (&(scale.*move)(S(6)) != &scale || scale.apply(7) != 42)
      return 9;
  }
  if (Counter::active != 0)
    return 6;
  if (service::step(7) != 7 || service::next() != 8 || service::step(1) != 9)
    return 7;
  return func(14);
}
#endif
