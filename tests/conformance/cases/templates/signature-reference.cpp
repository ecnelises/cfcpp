/* cf-test
purpose = "A function reference parameter deduces the types of the parameters of the referred function"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class R, class... A> constexpr int count(R (&f)(A...)) {
  return sizeof...(A);
}
int fn(int x) { return x; }
static_assert(count(fn) == 1);
int main() { return fn(42); }
