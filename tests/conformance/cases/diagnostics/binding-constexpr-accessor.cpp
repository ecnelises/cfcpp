/* cf-test
purpose = "A block constexpr binding must also constant-initialize the invented tuple element."
clauses = ["dcl.struct.bind", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <tuple>
struct Item {
  template<std::size_t I> int get() const && { return 42; }
};
template<> struct std::tuple_size<const Item> : std::integral_constant<std::size_t, 1> {};
template<> struct std::tuple_element<0, const Item> { using type = int; };
int f() {
  constexpr auto [n] = Item{}; // cf-fail
  return n;
}
