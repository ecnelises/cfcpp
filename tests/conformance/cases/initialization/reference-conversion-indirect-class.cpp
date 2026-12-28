/* cf-test
purpose = "Require the hypothetical class copy to be well-formed without actually copying a glvalue when binding the reference."
clauses = ["dcl.init.ref", "temp.deduct.conv", "over.match.conv", "over.match.copy", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Value { int n; };
struct Deleted {
  Deleted(const Deleted &) = delete;
};
class Inaccessible {
  Inaccessible(const Inaccessible &);
};
struct Source {
  template<class T> requires std::is_same_v<T, Value>
  operator T &() const;
};
Value stored{42};
template<class T> requires std::is_same_v<T, Value>
Source::operator T &() const { return stored; }

struct Bad {
  template<class T> requires (!std::is_const_v<T>)
  operator T &() const;
};
static_assert(std::is_convertible_v<Source, const Value &>);
static_assert(!std::is_convertible_v<Bad, const Deleted &>);
static_assert(!std::is_convertible_v<Bad, const Inaccessible &>);
int main() {
  const Value &v = Source{};
  return &v == &stored ? v.n : 1;
}
