// Compare the actual type descriptors across compilers. Include types
// which would decay if passed as ordinary function parameters.
#include <typeinfo>

namespace keys {
enum class Direction { left, right };
class Label {};
struct Node {
  int value;
};
template <class T, int N> struct Box {
  T data[N];
};
using Method = int (Node::*)() const noexcept;
using Factory = Node(Label *, Label *, Direction, Direction);
using Callback = int(char *, int (*)(int)) noexcept;
using Variadic = void(Node &, Node &, ...);
using Table = Box<Box<Label, 3>, 2>;
static const std::type_info *const types[] = {
    &typeid(int),       &typeid(const int *), &typeid(Node),
    &typeid(Direction), &typeid(Table),       &typeid(int Node::*),
    &typeid(Method),    &typeid(int[4]),      &typeid(int[5][3]),
    &typeid(int[]),     &typeid(int[][2]),    &typeid(const int (*)[4]),
    &typeid(int (*)[]), &typeid(Factory),     &typeid(Callback),
    &typeid(Variadic),  &typeid(void()),      &typeid(Callback *),
    &typeid(std::type_info),
};
} // namespace keys

// The class itself and its use in C++ signatures have the global
// MSVC name even when the spelling in the source is std::type_info.
const std::type_info &descriptor_type(const std::type_info &);
extern "C" const std::type_info *query_type(int index);
#ifdef PROVIDER
const std::type_info &descriptor_type(const std::type_info &object) {
  return typeid(object);
}
extern "C" const std::type_info *query_type(int index) {
  return keys::types[index];
}
#else
int main() {
  if (descriptor_type(typeid(int)) != typeid(std::type_info) ||
      typeid(*query_type(0)) != typeid(std::type_info))
    return 41;
  for (int i = 0; i < sizeof(keys::types) / sizeof(keys::types[0]); ++i) {
    const auto &foreign = *query_type(i);
    const auto &local = *keys::types[i];
    if (foreign != local || foreign.hash_code() != local.hash_code())
      return i + 1;
    if (foreign.before(local) || local.before(foreign))
      return 20 + i;
  }
  return 42;
}
#endif
