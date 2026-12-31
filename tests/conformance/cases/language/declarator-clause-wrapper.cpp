/* cf-test
purpose = "Parse a call inside a qualified functional conversion in a direct initializer."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
namespace api {
template <class T> struct Handle {
  T *p;
};
} // namespace api
struct Work {
  api::Handle<int> h;
};
int *unwrap(int *p) { return p; }
int main() {
  int value = 42;
  int *ptr = &value;
  Work work(api::Handle<int>(unwrap(ptr)));
  return *work.h.p;
}
