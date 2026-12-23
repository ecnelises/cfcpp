/* cf-test
purpose = "Evaluate inherited arguments before the first direct base."
clauses = ["class.inhctor.init", "class.base.init"]
mode = "run"
result = 42
*/
int order = 0;
int put(int digit) {
  order = order * 10 + digit;
  return digit;
}
struct First {
  First() { put(2); }
};
struct Next {
  int x;
  Next(int n) : x(n) { put(3); }
};
struct Last : First, Next {
  using Next::Next;
  int value = put(4);
};
int main() {
  Last d(put(1));
  return order == 1234 && d.x == 1 && d.value == 4 ? 42 : 1;
}
