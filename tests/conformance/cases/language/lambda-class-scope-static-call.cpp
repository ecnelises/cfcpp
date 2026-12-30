/* cf-test
purpose = "Resolve a later static member without capturing this."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct X {
  int result = [&] { return get(); }();
  static int get() { return 42; }
};
int main() {
  X x;
  return x.result;
}
