/* cf-test
purpose = "Accept a tuple protocol supplied by ADL only under the original C++20 requirements."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
#include <tuple>
namespace custom {
struct Row { int member; };
template<std::size_t I> int& get(Row& r) { return r.member; }
}
template<> struct std::tuple_size<custom::Row> : std::integral_constant<std::size_t, 1> {};
template<> struct std::tuple_element<0, custom::Row> { using type = int; };
template<class T> concept Projectable = requires(T& t) { std::views::keys(t); };
int main() {
#if __cplusplus < 202302L
  custom::Row data[]{{20}};
  return *std::views::keys(data).begin();
#else
  return Projectable<custom::Row[1]> ? 0 : 42;
#endif
}
