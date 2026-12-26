/* cf-test
purpose = "Publish dynamically instantiated variables and functions during reflection operations"
clauses = ["meta.reflection.substitute", "meta.reflection.extract"]
mode = "run"
result = 0
years = [26]
*/
#include <meta>

template <class T> constexpr int sz = sizeof(T);
template <class T> constexpr const char *tag = "ok";
template <class T> constexpr const int *ptr_to_sz = &sz<T>;
template <class T> constexpr T add1(T x) { return x + 1; }

static_assert(std::meta::extract<int>(std::meta::substitute(^^sz, {^^int})) ==
              sizeof(int));
static_assert(
    std::meta::extract<const char *>(std::meta::substitute(^^tag, {^^int}))[0] ==
    'o');
static_assert(
    [:std::meta::constant_of(std::meta::substitute(^^sz, {^^short})):] ==
    sizeof(short));
static_assert(*std::meta::extract<const int *>(
                  std::meta::substitute(^^ptr_to_sz, {^^long})) == sizeof(long));

consteval int test_ref() {
  auto rv = std::meta::substitute(^^sz, {^^double});
  const int &r = std::meta::extract<const int &>(rv);
  return r;
}

consteval int test_fn() {
  auto rf = std::meta::substitute(^^add1, {^^int});
  auto fp = std::meta::extract<int (*)(int)>(rf);
  return fp(41);
}

static_assert(test_ref() == sizeof(double));
static_assert(test_fn() == 42);

int main() {
  constexpr int a = test_ref();
  constexpr int b = test_fn();
  return (a == sizeof(double) && b == 42) ? 0 : 1;
}
