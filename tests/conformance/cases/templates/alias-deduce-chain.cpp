/* cf-test
purpose = "Deducing the underlying type follows multiple aliases across namespace boundaries"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
namespace A {
template <class T> struct Data {
  T value;
};
template <class T> using Wrapper = Data<T>;
template <class T> using More = Wrapper<T>;
} // namespace A
template <class T> int read(const A::More<T> &d) { return d.value; }
int main() { return read(A::Data<int>{42}); }
