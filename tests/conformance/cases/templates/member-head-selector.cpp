/* cf-test
purpose = "A qualified type that shares the name of a template parameter keeps its owner."
clauses = ["temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct Names { using T = int; };
template<class T> struct Box {
  template<class U> Names::T get(U);
};
template<class R> template<class V> Names::T Box<R>::get(V v) {
  return sizeof(R) == sizeof(long) ? v : 0;
}
int main() { return Box<long>{}.get(42); }
