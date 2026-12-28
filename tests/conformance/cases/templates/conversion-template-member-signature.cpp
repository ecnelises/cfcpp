/* cf-test
purpose = "Match an aliased member function pointer's class, cv-qualification and exception specification before permitting a noexcept drop."
clauses = ["temp.deduct.conv", "conv.fctptr", "temp.deduct.type", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  int get(int n) const noexcept { return n + 12; }
};
struct Other {};
template<class T> using Method = T (X::*)(int) const;
template<class T> using Safe = T (X::*)(int) const noexcept;
Method<int> field = &X::get;
struct MethodRef {
  template<class T> operator Method<T> &() const { return field; }
};
struct Source {
  template<class T> operator Safe<T>() const { return &X::get; }
};
static_assert(!std::is_convertible_v<Source, int (X::*)(int)>);
static_assert(!std::is_convertible_v<Source, int (Other::*)(int) const>);
static_assert(!std::is_convertible_v<MethodRef, Safe<int>>);
int main() {
  Method<int> actual = Source{};
  Method<int> &ref = MethodRef{};
  if (&ref != &field || ref != actual)
    return 1;
  return (X{}.*actual)(30);
}
