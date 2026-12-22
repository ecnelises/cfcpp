/* cf-test
purpose = "A static subscript operator converts to an ordinary function pointer"
clauses = ["over.sub","class.static.mfct"]
mode = "run"
result = 42
years = [23,26]
*/
struct A {
  static int operator[](int a) { return a; }
};
int main() {
  auto fn = &A::operator[];
  return fn(42);
}
