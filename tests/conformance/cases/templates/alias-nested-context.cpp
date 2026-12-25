/* cf-test
purpose = "Nested alias lookup uses its definition namespace even when the calling namespace has a homonym."
clauses = ["temp.alias", "temp.res"]
mode = "run"
result = 42
*/
namespace api {
template<class T> using Bind = T &;
template<class T> using Chosen = Bind<T>;
}
namespace other {
template<class T> using Bind = T *;
template<class T> using Selected = api::Chosen<T>;
}
int main() {
  int n = 1;
  other::Selected<int> r = n;
  r = 42;
  return n;
}
