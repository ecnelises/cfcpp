// [expr.call] Either initialization may occur first. The increments
// themselves are indeterminately sequenced. Only one order divides by zero.
int digits(int a, int b) { return 10 * a + b; }

int main() {
  int i = 1;
  int n = digits(i++, i++);
  return 378 / (21 - n);
}
