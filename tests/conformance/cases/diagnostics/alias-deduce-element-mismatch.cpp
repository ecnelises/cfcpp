/* cf-test
purpose = "Reject a pack if even one argument cannot match the projected pointer type."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int choose(Alias<U...>) { return 40 + sizeof...(U); }
int main() {
  return choose(List<int *, char>{}); // cf-fail
}
