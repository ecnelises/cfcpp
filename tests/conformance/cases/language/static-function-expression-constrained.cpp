/* cf-test
purpose = "Deduce from a static function with a satisfied constraint."
clauses = ["temp.deduct.call", "temp.constr.constr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int f(int x)
    requires(sizeof(T) == 4)
  {
    return x + 1;
  }
};
int main() {
  auto cb = A<int>{}.f;
  return cb(41);
}
