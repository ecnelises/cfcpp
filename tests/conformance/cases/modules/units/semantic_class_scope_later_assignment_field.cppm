export module semantic_class_scope_later_assignment_field;
export template<class T> struct X {
  X &operator=(const X &) noexcept(sizeof(a) == 4) = default;
  T a;
};
