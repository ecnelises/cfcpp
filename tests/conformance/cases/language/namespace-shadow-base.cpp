/* cf-test
purpose = "A class head with a base clause declares a new class in the inner namespace"
clauses = ["class.pre", "class.derived", "namespace.def"]
mode = "run"
result = 42
*/
namespace Outer {
struct Error {
  int code;
};
namespace Inner {
struct Error : Outer::Error {
  int offset;
};
} // namespace Inner
} // namespace Outer
int main() {
  Outer::Inner::Error e{{40}, 2};
  return e.code + e.offset;
}
