export module semantic_transfer_constraint_move_unsatisfied_exception;
export template<class T>
concept One = sizeof(T) > 0;
export template<class T>
concept Wide = One<T> && (sizeof(T) > 4);
export template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(T::missing)
    requires Wide<T>
  {
    n = 1;
  }
  X(X &&)
    requires One<T>
  {
    n = 42;
  }
};
