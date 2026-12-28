/* cf-test
purpose = "Preserve the selected static object, non-static member and function in pointer arguments."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
namespace ptr_case {
struct X {
  static int val;
};
int X::val;
template<int *P>
concept Test = P != nullptr;
template<class T>
concept Via = Test<&T::val>;
template<class T>
  requires Test<&X::val>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<X> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace ptr_case
namespace pm_case {
struct S {
  int k;
};
template<int S::*P>
concept Test = P != nullptr;
template<class T>
concept Via = Test<&T::k>;
template<class T>
  requires Test<&S::k>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<S> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace pm_case
namespace ptrfun_case {
struct S {
  static constexpr int f() { return 4; }
};
template<int (*F)()>
concept Valid = F() != 0;
template<class T>
concept Via = Valid<&T::f>;
template<class T>
  requires Valid<&S::f>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<S> && true)
int choose(T) {
  return 42;
}
int run() { return choose(0); }
} // namespace ptrfun_case
int main() {
  return ptr_case::run() == 42 && pm_case::run() == 42 &&
                 ptrfun_case::run() == 42
             ? 42
             : 1;
}
