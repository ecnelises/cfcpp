/* cf-test
purpose = "A using-declaration in the alias definition scope selects the class despite a later homonym."
clauses = ["temp.alias", "temp.arg.type"]
mode = "run"
result = 42
*/
namespace lib {
template<class T> struct Box { T value; };
}
namespace api {
using lib::Box;
template<class T> using Alias = Box<T>;
}
template<class T> struct Box { T member; };
int main() {
  api::Alias<int> a{42};
  lib::Box<int> &b = a;
  return b.value;
}
