/* cf-test
purpose = "Prefer a specific template in a namespace over a free class parameter."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
namespace ns {
template<class T> struct C {
  T x;
};
} // namespace ns
template<class...> inline constexpr int select = 0;
template<class M, class T> inline constexpr int select<M T::*> = 1;
template<class T> inline constexpr int select<T ns::C<T>::*> = 42;
int main() { return select<int ns::C<int>::*>; }
