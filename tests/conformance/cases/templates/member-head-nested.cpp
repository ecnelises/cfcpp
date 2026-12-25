/* cf-test
purpose = "A nested class member template preserves the depth of an outer type parameter."
clauses = ["temp.mem", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct Outer {
  struct Inner { template<class U> T get(U); };
};
template<class R> template<class V> R Outer<R>::Inner::get(V v) { return v; }
int main() { return Outer<int>::Inner{}.get(42L); }
