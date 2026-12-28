/* cf-test
purpose = "Separate adjacent closers in the type arguments of a dependent destructor."
clauses = ["expr.prim.id.dtor", "temp.names", "temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct Box {};
template<class T> struct Wrap {};
template<class T> constexpr bool finish(Wrap<Box<T>> &w) {
  return noexcept(w.~Wrap<Box<T>>());
}
int main() {
  Wrap<Box<int>> w;
  return finish(w) ? 42 : 1;
}
