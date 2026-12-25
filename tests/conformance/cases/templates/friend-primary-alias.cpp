/* cf-test
purpose = "A namespace alias naming a friend grants all specializations access"
clauses = ["temp.friend", "class.friend", "namespace.alias"]
mode = "run"
result = 42
*/
namespace tools { template<class T> struct Read; }
namespace alias = tools;
struct Box {
private:
  int value = 21;
  template<class T> friend struct alias::Read;
};
namespace tools {
template<class U> struct Read { int get(Box &b) { return b.value; } };
template<class U> struct Read<U *> { int get(Box &b) { return b.value; } };
}
int main() {
  Box b;
  return tools::Read<long>{}.get(b) + tools::Read<int *>{}.get(b);
}
