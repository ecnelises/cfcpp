/* cf-test
purpose = "Skip constraints on a specialization of an unrelated primary."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.constr.decl"]
mode = "run"
result = 42
*/
namespace north {
template <class T> struct Box {};
template <class T> using Outer = Box<T>;
} // namespace north
namespace south {
template <class T> struct Box {};
} // namespace south
struct Mix : north::Box<int>, south::Box<char> {};

template <class T> struct Trap {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = true;
};
int pick(north::Box<int>) { return 42; }
template <class T>
  requires(Trap<T>::value)
int pick(south::Box<T>) {
  return 0;
}
int main() { return pick(north::Box<int>{}); }
