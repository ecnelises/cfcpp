/* cf-test
purpose = "Compare the deduced address against both qualified spellings."
clauses = ["over.over"]
mode = "run"
result = 42
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X);
} // namespace left
namespace right {
extern "C" int read_value(left::X x) { return x.n; }
} // namespace right
using left::read_value;
using right::read_value;
int main() {
  auto p = &read_value;
  if (p != &right::read_value || p != &left::read_value)
    return 1;
  return p(left::X{42});
}
