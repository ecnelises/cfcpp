/* cf-test
purpose = "Keep the hidden decomposition object alive across the whole expansion"
clauses = ["stmt.expand", "class.temporary"]
mode = "run"
result = 42
years = [26]
*/
int n;
struct X {
  int i;
  ~X() { n += i; }
};
struct S {
  X first;
  X second;
};
int main() {
  int sum = 0;
  template for (auto &&v : S{{20}, {22}}) {
    if (n != 0)
      return 2;
    sum += v.i;
  }
  return n == sum ? n : 1;
}
