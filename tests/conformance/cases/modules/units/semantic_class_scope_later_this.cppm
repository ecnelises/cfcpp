export module semantic_class_scope_later_this;
export template<class T> struct X {
  int f() const noexcept(sizeof(this->v) == 4) { return 0; }
  T v;
};
