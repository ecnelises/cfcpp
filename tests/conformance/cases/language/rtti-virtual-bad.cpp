/* cf-test
purpose = "A failed reference cross-cast through a shared base throws bad_cast before a successful cross-cast."
clauses = ["expr.dynamic.cast", "class.mi"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct Base {
  virtual int get() const { return 42; }
};
struct West : virtual Base {};
struct East : virtual Base {};
struct Both : West, East {};
struct Third : virtual Base {};
int test(const East &x) {
  try {
    (void)dynamic_cast<const Third &>(x);
    return 1;
  } catch (const std::bad_cast &) {
    return dynamic_cast<const West &>(x).get();
  }
}
int main() {
  Both d;
  return test(d);
}
