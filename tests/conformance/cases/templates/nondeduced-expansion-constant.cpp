/* cf-test
purpose = "Apply the same non-deduced list rule to constant arguments."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
namespace nttp_test {
template<int...> struct Seq {};
template<int... U> int choose(Seq<U..., 9>, Seq<U...>) { return (0 + ... + U); }
int choose(...) { return 1; }
int run() { return choose(Seq<10, 20, 12, 9>{}, Seq<10, 20, 12>{}); }
} // namespace nttp_test
namespace nttpa_test {
template<int...> struct Seq {};
template<int... U> int choose(Seq<U..., 9>) { return 0; }
int choose(...) { return 42; }
int run() { return choose(Seq<10, 9>{}); }
} // namespace nttpa_test
int main() {
  return nttp_test::run() == 42 && nttpa_test::run() == 42 ? 42 : 1;
}
