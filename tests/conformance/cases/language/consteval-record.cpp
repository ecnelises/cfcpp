/* cf-test
purpose = "Read an immediate class prvalue in a callable constexpr definition."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
struct X {
  int value;
};
consteval X make(int i) { return X{twice(i)}; }
constexpr int sum(int k) { return k + make(20).value; }
int main() {
  int x = 2;
  return sum(x);
}
