/* cf-test
purpose = "A static member and a namespace object retain distinct pointer identities."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int var;
struct X {
  static int val;
};
int X::val;
template<int *P>
concept Test = P != nullptr;
template<class T>
concept Via = Test<&T::val>;
template<class T>
  requires Test<&var>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<X> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
