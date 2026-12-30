/* cf-test
purpose = "Failed member lookup removes a template and leaves the fallback viable."
clauses = ["temp.deduct.call", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
template<class T> int f(T, Box<typename T::Item, T::value> *p) { return 1; }
int f(...) { return 42; }
int main() { return f(0, nullptr); }
