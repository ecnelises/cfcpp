/* cf-test
purpose = "A nested-name-specifier can select the nominated class despite a same-named field."
clauses = ["basic.lookup.unqual", "namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace Box {
struct M {
  using A = int;
};
} // namespace Box
using namespace Box;
struct X {
  int M;
  M::A a;
};
int main() { return X{3, 42}.a; }
