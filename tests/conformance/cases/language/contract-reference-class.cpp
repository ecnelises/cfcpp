/* cf-test
purpose = "A non-trivial result binding names the caller-provided destination."
clauses = ["dcl.contract.res", "class.temporary"]
mode = "run"
result = 42
years = [26]
*/
struct T {
  int n;
  T(int n) : n(n) {}
  T(const T &) = delete;
};
T f(T *const out) post(r : &r == out) { return T(42); }
int main() {
  T x = f(&x);
  return x.n;
}
