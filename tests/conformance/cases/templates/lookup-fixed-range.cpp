/* cf-test
purpose = "A fixed reference parameter keeps the endpoint functions visible at definition."
clauses = ["stmt.ranged", "temp.dep.candidate"]
mode = "run"
result = 42
*/
namespace lib {
struct R {
  int a[2];
};
int old[2] = {19, 23};
int recent[2] = {1, 2};
constexpr const int *begin(const R &) { return old; }
constexpr const int *end(const R &) { return old + 2; }
} // namespace lib
template<class T> int f(lib::R &r) {
  int s = 0;
  for (int x : r)
    s += x;
  return s;
}
namespace lib {
int *begin(R &) { return recent; }
int *end(R &) { return recent + 2; }
} // namespace lib
int main() {
  lib::R r{};
  return f<int>(r) == 42 ? 42 : 1;
}
