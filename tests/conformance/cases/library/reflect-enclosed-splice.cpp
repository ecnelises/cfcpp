/* cf-test
purpose = "Disambiguate non-type and type splices in enclosed_type callers"
clauses = ["basic.splice", "expr.sizeof", "expr.typeid", "dcl.align"]
mode = "run"
result = 0
years = [26]
*/
#include <meta>
#include <new>
#include <type_traits>
#include <typeinfo>

constexpr int k = 42;
constexpr auto rk = ^^k;
int g = 5;
constexpr int align_val = 16;

struct Holder {
  double d;
};

struct alignas([:^^align_val:]) AlignVal {
  char c;
};

struct alignas([:^^double:]) AlignType {
  char c;
};

static_assert(sizeof([:rk:]) == sizeof(int));
static_assert(sizeof [:rk:] == sizeof(int));
static_assert(sizeof([:^^Holder::d:]) == sizeof(double));
static_assert(sizeof([:^^int:]) == sizeof(int));
static_assert(sizeof(typename [:^^int:]) == sizeof(int));

static_assert(std::is_same_v<decltype([:^^g:]), int>);
static_assert(std::is_same_v<decltype(([:^^g:])), int &>);

constexpr int y = ([:rk:]) + 1;
static_assert(y == 43);
constexpr int c = ([:^^int:])3.5;
static_assert(c == 3);

static_assert(alignof(AlignVal) == 16);
static_assert(alignof(AlignType) >= alignof(double));

alignas(int) unsigned char buf[sizeof(int)];

int main() {
  bool t1 = (typeid([:rk:]) == typeid(int));
  bool t2 = (typeid([:^^int:]) == typeid(int));
  int *p = new ([:^^buf:]) int(7);
  int v = *p;
  return (t1 && t2 && v == 7 && y == 43 && c == 3) ? 0 : 1;
}
