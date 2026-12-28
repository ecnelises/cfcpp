/* cf-test
purpose = "Resolve a fixed alias and a qualified type in the scope that supplied the argument."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
namespace elide_case {
namespace N {
struct A {
  int v;
};
} // namespace N
using B = N::A;
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<sizeof(T)>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<B> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace elide_case
namespace names_case {
namespace X {
struct A {
  static constexpr int value = 4;
};
} // namespace X
namespace Other {
struct A {
  static constexpr int value = 8;
};
} // namespace Other
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<X::A> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace names_case
namespace nsalias_case {
namespace X {
struct A {
  static constexpr int value = 4;
};
} // namespace X
namespace Y = X;
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Y::A> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace nsalias_case
int main() {
  return elide_case::run() == 42 && names_case::run() == 42 &&
                 nsalias_case::run() == 42
             ? 42
             : 1;
}
