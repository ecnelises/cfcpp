/* cf-test
purpose = "Casting to a second base and the derived type identifies subobjects of the same exception."
clauses = ["propagation","except.handle"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <exception>
struct X {
  int x;
};
struct Y {
  int y;
};
struct T : X, Y {};
int main() {
  auto p = std::make_exception_ptr(T{{1}, {42}});
  auto b = std::exception_ptr_cast<Y>(p);
  auto d = std::exception_ptr_cast<T>(p);
  if (!b || !d || &*b != static_cast<const Y *>(&*d))
    return 2;
  return b->y;
}
