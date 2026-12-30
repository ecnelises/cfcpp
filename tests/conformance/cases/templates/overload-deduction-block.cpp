/* cf-test
purpose = "Honor overloads declared in the block of the call."
clauses = ["temp.deduct.call", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() {
  int f(int);
  int f(char);
  return g(f);
}
