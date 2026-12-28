/* cf-test
purpose = "Accept a constexpr implicit conversion for a function, constant or type parameter pack index."
clauses = ["expr.prim.pack.index", "dcl.type.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
namespace call_test {
struct Index {
  constexpr operator unsigned() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) { return args...[Index{}]; }
int run() { return elem(1, 42); }
} // namespace call_test
namespace auto_test {
struct Index {
  constexpr operator unsigned() const { return 1; }
};
template<int... N> constexpr auto elem() { return N...[Index{}]; }
int run() { return elem<1, 42>(); }
} // namespace auto_test
namespace type_test {
struct Index {
  constexpr operator unsigned() const { return 1; }
};
template<class... T> using Elem = T...[Index{}];
int run() { return 38 + sizeof(Elem<char, int>); }
} // namespace type_test
int main() {
  return call_test::run() == 42 && auto_test::run() == 42 &&
                 type_test::run() == 42
             ? 42
             : 1;
}
