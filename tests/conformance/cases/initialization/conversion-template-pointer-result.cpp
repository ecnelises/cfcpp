/* cf-test
purpose = "Keep qualification changes while excluding base, void pointer, boolean and member pointer adjustments from conversion template results."
clauses = ["temp.deduct.conv", "over.ics.user", "over.match.conv", "conv.qual", "over.match.ref"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Base { int n; };
struct Derived : Base {};
Derived item{{42}};
struct Pointer {
  template<class = void> operator Derived *() const { return &item; }
};
struct Reference {
  template<class = void> operator Derived &() const { return item; }
};
using Member = int Base::*;
struct Field {
  template<class = void> operator Member() const { return &Base::n; }
};
static_assert(std::is_convertible_v<Pointer, const Derived *>);
static_assert(!std::is_convertible_v<Pointer, const Base *>);
static_assert(!std::is_convertible_v<Pointer, void *>);
static_assert(!std::is_convertible_v<Pointer, bool>);
static_assert(!std::is_convertible_v<Reference, const Base &>);
static_assert(!std::is_convertible_v<Field, int Derived::*>);
static_assert(std::is_convertible_v<Field, const int Base::*>);

int main() {
  const Derived *ptr = Pointer{};
  const Derived &ref = Reference{};
  const int Base::*field = Field{};
  return ptr == &ref ? ref.*field : 0;
}
