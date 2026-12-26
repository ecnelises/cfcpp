/* cf-test
purpose = "Support C++26 splice types in conversion functions, explicit conversion calls, out-of-class definitions, pointer conversions, and conversion function templates."
clauses = ["class.conv.fct", "basic.splice"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

template <class T> struct Box {
  T v;
};

struct S {
  int x;
  constexpr operator [:^^int:]() const { return x; }
  constexpr operator [:^^long:]() const;
  constexpr explicit operator [:^^Box:]<int>() const { return {x + 1}; }
  constexpr operator [:^^int:] *() const { return nullptr; }
};

constexpr S::operator [:^^long:]() const { return x + 2; }

struct TConv {
  int x;
  template <class U> constexpr operator U() const { return U(x + 3); }
};

constexpr int check_all() {
  S s{10};
  int a = s;                              // 10
  int b = s.operator [:^^int:]();         // 10
  long c = s;                             // 12
  Box<int> d = static_cast<Box<int>>(s);  // 11
  int *p = s;                             // nullptr
  int e = TConv{10}.operator [:^^int:](); // 13
  return (p == nullptr && a == 10 && b == 10 && c == 12 && d.v == 11 && e == 13)
             ? 42
             : 1;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
