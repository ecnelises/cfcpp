/* cf-test
purpose = "Evaluate the discarded object expression once for a static variable template."
clauses = ["temp.names", "expr.ref", "temp.static"]
mode = "run"
result = 42
*/
int count;
struct X {
  template<class T> static constexpr int v = 40 + sizeof(T);
};
X obj;
X &receiver() {
  ++count;
  return obj;
}
int main() {
  int r = receiver().template v<char>;
  return count + r;
}
