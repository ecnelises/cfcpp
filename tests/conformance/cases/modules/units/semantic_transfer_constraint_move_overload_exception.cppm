export module semantic_transfer_constraint_move_overload_exception;
export template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(T::missing) { n = 42; }
  X(X &&) noexcept(true)
    requires(sizeof(T) > 0)
  {
    n = 42;
  }
};
