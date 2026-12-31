/* cf-test
purpose = "Look up a terminal type through a namespace alias, a class alias and an inherited type alias."
clauses = ["temp.res", "basic.lookup.qual", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace API {
struct Root {
  struct Box { using Type = int; };
  using Item = Box;
};
struct Holder : Root {};
using Model = Holder;
}
namespace Alias = API;
template<class T> int read(T x) {
  Alias::Model::Item::Type *p = &x, *q = p;
  if (API::Holder::Item *item = nullptr) return 0;
  return *q;
}
int main() { return read(42); }
