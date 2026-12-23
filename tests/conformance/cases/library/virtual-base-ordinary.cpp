/* cf-test
purpose = "A non-virtual ancestor of a virtual base remains a non-virtual base."
clauses = ["meta.rel","class.mi"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <type_traits>
struct Base {};
struct A : Base {};
template <class T> struct X : virtual T {};
union U {
  int n;
};
static_assert(!std::is_virtual_base_of_v<Base, X<A>>);
static_assert(std::is_virtual_base_of_v<A, X<A>>);
static_assert(!std::is_virtual_base_of_v<U, X<A>> &&
              !std::is_virtual_base_of_v<Base, int> &&
              !std::is_virtual_base_of_v<Base, X<A> &>);
int main() { return 42; }
