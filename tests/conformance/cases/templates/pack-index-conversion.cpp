/* cf-test
purpose = "Accept non-narrowing standard conversions following the selected user-defined conversion."
clauses = ["expr.prim.pack.index", "expr.const.const", "class.conv.fct"]
years = [26]
mode = "run"
result = 42
*/
namespace enum_test {
enum Slot : int { One = 1 };
struct Index {
  constexpr operator Slot() const { return One; }
};
template<class... T> constexpr auto elem(T... args) { return args...[Index{}]; }
int run() { return elem(1, 42); }
} // namespace enum_test
namespace bool_test {
struct Index {
  constexpr operator bool() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) { return args...[Index{}]; }
int run() { return elem(1, 42); }
} // namespace bool_test
namespace int_test {
struct Index {
  constexpr operator long() const { return 1; }
};
template<class... T> constexpr auto elem(T... args) { return args...[Index{}]; }
int run() { return elem(1, 42); }
} // namespace int_test
int main() {
  return enum_test::run() == 42 && bool_test::run() == 42 &&
                 int_test::run() == 42
             ? 42
             : 1;
}
