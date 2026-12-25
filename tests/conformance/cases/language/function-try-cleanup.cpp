/* cf-test
purpose = "Destroy protected locals before entering the function handler and destroy parameters after leaving it"
clauses = ["except.handle", "except.ctor"]
mode = "run"
result = 42
*/
int count;
struct Watch {
  int delta;
  ~Watch() { count += delta; }
};
int value(Watch w) try {
  Watch inner{40};
  throw 0;
} catch (...) {
  return count;
}
int main() {
  int n = value(Watch{2});
  return n == 40 ? count : 0;
}
