/* cf-test
purpose = "Check constructor arguments before initializing fields and check the constructed object afterward."
clauses = ["dcl.contract.func", "class.cdtor", "class.base.init"]
mode = "run"
result = 42
years = [26]
*/
int f(int n) pre(n >= 0);
int f(int i) { return i; }
struct S {
  int x;
  S(int i) pre(i >= 0) post(x > 0) : x(i) {}
  ~S() pre(x > 0) post(true) {}
};
int main() {
  S s{42};
  return f(s.x);
}
