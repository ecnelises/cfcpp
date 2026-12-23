/* cf-test
purpose = "Match partial specializations by primary template identity."
clauses = ["temp.spec.partial.match", "temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match", "temp.deduct.type"]
*/
namespace north {
template <class T> struct Box {};
template <class T> using Outer = Box<T>;
} // namespace north
namespace south {
template <class T> struct Box {};
} // namespace south
struct Mix : north::Box<int>, south::Box<char> {};

template <class T> struct Classify {
  static constexpr int value = 0;
};
template <class T> struct Classify<north::Box<T>> {
  static constexpr int value = 40;
};
template <class T> struct Classify<south::Box<T>> {
  static constexpr int value = 2;
};
int main() {
  return Classify<north::Box<int>>::value + Classify<south::Box<int>>::value;
}
