/* cf-test
purpose = "An invented tuple element variable of a constinit binding also requires constant initialization."
clauses = ["dcl.pre", "dcl.struct.bind", "dcl.constinit"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <tuple>
struct Item {
  template<std::size_t I> int get() && { return 42; }
};
template<> struct std::tuple_size<Item> : std::integral_constant<std::size_t, 1> {};
template<> struct std::tuple_element<0, Item> { using type = int; };
constinit auto [n] = Item{}; // cf-fail
