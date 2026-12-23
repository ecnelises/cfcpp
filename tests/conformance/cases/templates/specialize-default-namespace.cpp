/* cf-test
purpose = "A qualified specialization finds the default in the primary namespace."
clauses = ["temp.param", "temp.expl.spec"]
mode = "run"
result = 42
*/
namespace api {
struct Tag {};
template <class T, class U = Tag> struct Wrap {
  int n = 0;
};
} // namespace api
struct Tag {};
template <> struct api::Wrap<short> {
  int n = 42;
};
int main() {
  return api::Wrap<short, Tag>{}.n + api::Wrap<short, api::Tag>{}.n;
}
