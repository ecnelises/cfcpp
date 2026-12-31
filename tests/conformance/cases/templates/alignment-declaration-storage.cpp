/* cf-test
purpose = "Retain an aligned local byte array through pointer deduction."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(T) unsigned char bytes[sizeof(T)];
  auto p = bytes;
  *p = 42;
  return *p;
}
int main() { return f(X{}); }
