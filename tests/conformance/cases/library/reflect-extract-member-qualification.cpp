/* cf-test
purpose = "Reflected fields require safe qualification at every layer. Data and function members must retain their original class, including private and virtual bases."
clauses = ["meta.reflection.extract", "conv.qual", "meta.reflection.exception"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Base {
  int *ptr;
  int x = 42;
  int read() const noexcept { return x; }
};
struct Virtual : virtual Base {};
struct Private : private Base {};
using Field = const int *const Base::*;
using Unsafe = const int *Base::*;
template<class T> consteval bool rejected(info item) {
  try {
    (void)extract<T>(item);
    return false;
  } catch (const exception &) { return true; }
}
static_assert(rejected<Unsafe>(^^Base::ptr));
static_assert(rejected<void *Base::*>(^^Base::ptr));
static_assert(rejected<int Virtual::*>(^^Base::x));
static_assert(rejected<int Private::*>(^^Base::x));
static_assert(rejected<int (Virtual::*)() const>(^^Base::read));
static_assert(rejected<int (Private::*)() const>(^^Base::read));
int main() {
  int n = 19;
  Base value{&n, 23};
  constexpr auto data = extract<Field>(^^Base::ptr);
  constexpr auto get = extract<int (Base::*)() const>(^^Base::read);
  return *(value.*data) + (value.*get)();
}
