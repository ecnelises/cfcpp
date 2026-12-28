/* cf-test
purpose = "Deduce integer arguments expanded directly and inside a sequence of type arguments."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace vals_test {
template<int> struct I {};
template<class... T> struct List {};
template<int... A> using Tags = List<I<A>...>;
template<int... Ns> int choose(Tags<Ns...>) { return (0 + ... + Ns); }
int run() { return choose(List<I<12>, I<15>, I<15>>{}); }
} // namespace vals_test
namespace vals0_test {
template<int... N> struct List {};
template<int... N> using Tags = List<3, N...>;
template<int... Ns> int choose(Tags<Ns...>) { return (0 + ... + Ns); }
int run() { return choose(List<3, 12, 30>{}); }
} // namespace vals0_test
int main() {
  return vals_test::run() == 42 && vals0_test::run() == 42 ? 42 : 1;
}
