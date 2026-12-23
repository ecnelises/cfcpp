/* cf-test
purpose = "Resolve an inline namespace before testing a base template."
clauses = ["temp.deduct.call", "temp.deduct.type", "namespace.def"]
mode = "run"
result = 42
*/
namespace api {
inline namespace v1 {
template <class T> struct Box {};
} // namespace v1
} // namespace api
namespace other {
template <class T> struct Box {};
} // namespace other
struct Mix : api::Box<int>, other::Box<char> {};
template <class T> int pick(api::Box<T> *) { return 38 + sizeof(T); }
int main() {
  Mix x;
  return pick(&x);
}
