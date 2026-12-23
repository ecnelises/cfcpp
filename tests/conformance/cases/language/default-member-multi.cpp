/* cf-test
purpose = "Distinguish commas in template arguments from subsequent member declarators"
clauses = ["class.mem","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <class T, class U> constexpr int add(T a, U b) { return a + b; }
struct A {
  int x = add<int, int>(20, 21), y = x + 1;
};
int main() {
  A a;
  return a.y;
}
