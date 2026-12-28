/* cf-test
purpose = "Preserve pending specializations and defaults across class and struct declarations with renamed parameters."
clauses = ["basic.link", "temp.over.link", "temp.param", "dcl.type.elab"]
mode = "run"
result = 42
*/
template<class X, class U = X *> class Box;
using Link = Box<int> *;
template<typename T, typename Ptr> struct Box {
  T value;
  Ptr ptr;
};
int main() {
  Box<int> a{42, nullptr};
  Link b = &a;
  return b->value;
}
