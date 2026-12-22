/* cf-test
purpose = "A function address supplied explicitly names the original function"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
int add(int n) { return n + 1; }
template <auto f> int g(int n) { return f(n); }
int main() { return g<&add>(41); }
