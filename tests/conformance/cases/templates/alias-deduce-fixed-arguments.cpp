/* cf-test
purpose = "Project each fixed alias argument separately and preserve the position of the forwarded pack."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace mixed_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int choose(Alias<int, U...>) { return 40 + sizeof...(U); }
int run() { return choose(List<int *, char *, short *>{}); }
} // namespace mixed_test
namespace fixed_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class U> int choose(Alias<U, int>) { return 40 + sizeof(U); }
int run() { return choose(List<short *, int *>{}); }
} // namespace fixed_test
namespace defaulted_test {
template<class... T> struct List {};
template<class A = long, class... T> using Alias = List<A, T *...>;
template<class... U> int choose(Alias<char, U...>) { return 40 + sizeof...(U); }
int run() { return choose(List<char, short *, int *>{}); }
} // namespace defaulted_test
namespace zero_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int choose(Alias<char, U...>) { return 42 - sizeof...(U); }
int run() { return choose(List<char *>{}); }
} // namespace zero_test
int main() {
  return mixed_test::run() == 42 && fixed_test::run() == 42 &&
                 defaulted_test::run() == 42 && zero_test::run() == 42
             ? 42
             : 1;
}
