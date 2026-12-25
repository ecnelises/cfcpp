struct A {};
constexpr int tag(A) { return 1; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
struct Inner { B<A> b; }; struct D { Inner x; };
D value1;
