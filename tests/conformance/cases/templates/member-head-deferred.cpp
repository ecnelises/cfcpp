/* cf-test
purpose = "An earlier call fixes the specialization identity before its definition supplies new parameter names."
clauses = ["temp.mem", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> T get(U);
};
int use() { return Box<int>{}.get(21); }
template<class R> template<class V> R Box<R>::get(V v) {
  R n = 21;
  return n + v;
}
int main() { return use(); }
