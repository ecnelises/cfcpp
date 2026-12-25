/* cf-test
purpose = "Select a matching partial specialization before forming the fields in a primary definition."
clauses = ["temp.inst", "temp.spec.partial"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.inst", "temp.class.spec"]
*/
template<class T> struct Holder { T data[1]; };
template<class T> struct Holder<T&> { T &ref; };
int main() {
  int value = 42;
  Holder<int&> h{value};
  return h.ref;
}
