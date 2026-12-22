/* cf-test
purpose = "An exception from destroying an array element still destroys the remaining elements."
clauses = ["except.ctor"]
mode = "run"
result = 42
hosted = false
*/
int sequence;
struct E {
  int n;
  ~E() noexcept(false) {
    sequence = sequence * 10 + n;
    if (n == 2)
      throw 12;
  }
};
int main() {
  try {
    E a[3]{{1}, {2}, {3}};
  } catch (int x) {
    return sequence == 321 ? x + 30 : 1;
  }
  return 2;
}
