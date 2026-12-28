/* cf-test
purpose = "A block-scope function declaration is absent from type-only lookup."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace lib {
struct Tag {
  static int f() { return 42; }
};
} // namespace lib
using K = lib::Tag;
int main() {
  using namespace lib;
  int K(int);
  return K::f();
}
