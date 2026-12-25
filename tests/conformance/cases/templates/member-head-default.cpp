/* cf-test
purpose = "A default type argument from the declaration names the original class parameter."
clauses = ["temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U = T> int size();
};
template<class R> template<class V> int Box<R>::size() {
  return sizeof(V) == sizeof(long) ? 42 : 1;
}
int main() { return Box<long>{}.size(); }
