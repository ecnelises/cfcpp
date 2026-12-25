struct A {};
constexpr int tag(A) { return 1; }
template<class T> struct B {
  B() requires (tag(T{}) == 1) {}
  B(int = 0) requires (tag(T{}) == 2) {}
};
struct D : B<A> {};
void use1() { D d[2]; }
