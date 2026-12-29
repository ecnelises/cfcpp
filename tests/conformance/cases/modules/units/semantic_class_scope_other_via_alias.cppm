export module semantic_class_scope_other_via_alias;
export namespace A {
template<class T, class U> struct X {
  using Other = ::A::X<U, T>;
  using P = T;
  int f() const { return sizeof(typename Other::P) + 38; }
};
} // namespace A
