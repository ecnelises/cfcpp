/* cf-test
purpose = "A qualified alias template found through a namespace alias keeps cv-qualification on each layer."
clauses = ["temp.alias", "namespace.alias"]
mode = "run"
result = 42
*/
namespace lib {
template<class T> using Pointer = T *;
}
namespace names = lib;
template<class T> using A = names::Pointer<const T>;
template<class U> using B = const A<U> &;
int main() {
  int value = 42;
  A<int> p = &value;
  B<int> q = p;
  return *q;
}
