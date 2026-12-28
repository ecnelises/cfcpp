export module semantic_transfer_constraint_move_trivial_class;
export template<class T>
concept Any = sizeof(T) > 0;
export template<class T>
concept Wide = Any<T> && (sizeof(T) > 4);
export template<class T> struct X {
  int n;
  X() = default;
  X(X &&)
    requires Wide<T>
  {
    n = 1;
  }
  X(X &&)
    requires Any<T>
  = default;
};
