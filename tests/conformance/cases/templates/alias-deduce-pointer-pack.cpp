/* cf-test
purpose = "Transform a deduced alias pack to pointers or lvalue references, including an empty expansion."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace ptr_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int choose(Alias<U...>) { return 40 + sizeof...(U); }
int run() { return choose(List<int *, char *>{}); }
} // namespace ptr_test
namespace ptr0_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int choose(Alias<U...>) { return 42 - sizeof...(U); }
int run() { return choose(List<>{}); }
} // namespace ptr0_test
namespace ref_test {
template<class... T> struct List {};
template<class... T> using Alias = List<T &...>;
template<class... U> int choose(Alias<U...>) { return 40 + sizeof...(U); }
int run() { return choose(List<int &, char &>{}); }
} // namespace ref_test
int main() {
  return ptr_test::run() == 42 && ptr0_test::run() == 42 &&
                 ref_test::run() == 42
             ? 42
             : 1;
}
