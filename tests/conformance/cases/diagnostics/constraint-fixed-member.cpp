/* cf-test
purpose = "Two pointer-to-member arguments denote different fields of the same class."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct S {
  int k;
  int j;
};
template<int S::*P>
concept Test = P != nullptr;
template<class T>
concept Via = Test<&T::k>;
template<class T>
  requires Test<&S::j>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<S> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
