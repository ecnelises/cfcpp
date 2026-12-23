/* cf-test
purpose = "Bind explicit arguments before testing a dependent constraint."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.deduct", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class A, class B> struct Box {};
template <class T> struct Bad {
  static_assert(sizeof(T) == 0);
  static constexpr bool enabled = true;
};
template <class A, class B>
  requires Bad<B>::enabled
int choose(Box<A, B>) {
  return 1;
}
template <class A> int choose(...) { return 42; }
int main() { return choose<int>(Box<char, long>{}); }
