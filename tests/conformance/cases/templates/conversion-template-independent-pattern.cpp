/* cf-test
purpose = "Conversion result deduction does not search bases of the destination or treat a scalar as one initializer-list element before constraints."
clauses = ["temp.deduct.conv", "temp.deduct.call", "temp.constr.constr"]
mode = "run"
result = 42
*/
#include <initializer_list>
#include <type_traits>
template<class T> struct Base {};
struct Derived : Base<int> {};
template<class T> struct Poison {
  static_assert(sizeof(T) == 0);
};
struct Source {
  template<class T> requires (sizeof(Poison<T>) > 0)
  operator Base<T> *() const;
  template<class T> requires (sizeof(Poison<T>) > 0)
  operator std::initializer_list<T>() const;
};
static_assert(!std::is_convertible_v<Source, Derived *>);
static_assert(!std::is_convertible_v<Source, int>);
int main() { return 42; }
