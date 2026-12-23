/* cf-test
purpose = "Determine a function result type in decltype without destruction."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X() { T::missing(); }
};
X<int> g();
using R = decltype(g());
int main() { return sizeof(R) ? 42 : 1; }
