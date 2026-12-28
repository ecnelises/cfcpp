export module semantic_transfer_constraint_move_unused_exception;
export template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(T::missing) { n = 42; }
};
