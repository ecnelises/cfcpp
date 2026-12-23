/* cf-test
purpose = "Rank function templates from different nominated namespaces together."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace a {
template <class T> int read(T) { return 1; }
} // namespace a
namespace b {
template <class T> int read(T *p) { return *p; }
} // namespace b
int main() {
  using namespace a;
  using namespace b;
  int n = 42;
  return read(&n);
}
