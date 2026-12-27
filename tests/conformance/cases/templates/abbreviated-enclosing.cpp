/* cf-test
purpose = "A qualified abbreviated definition keeps the enclosing template binding in both the signature and body."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct Value {
  T add(auto, T);
};
template<class U> U Value<U>::add(auto n, U m) {
  U x = n;
  return x + m;
}
int main() { return Value<int>{}.add(40, 2); }
