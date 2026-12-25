/* cf-test
purpose = "A handler of an ordinary function-try-block sees the function parameters and can return a value"
clauses = ["except.handle", "except.pre"]
mode = "run"
result = 42
*/
int adjust(int n) try {
  if (n > 0)
    throw 2;
  return 0;
} catch (int delta) {
  return n + delta;
}
int main() { return adjust(40) + adjust(0); }
