export module semantic_transfer_constraint_copy_unused_exception;
export template<class T> struct X {
  int n;
  X() = default;
  X(const X &) noexcept(T::missing) { n = 42; }
};
