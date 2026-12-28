export module semantic_transfer_constraint_bad_copy_no_implicit;
export template<class T>
concept Any = sizeof(T) > 0;
export template<class T>
concept Wide = Any<T> && (sizeof(T) > 4);
export template<class T> struct X {
  int n;
  X() = default;
  X(const X &)
    requires Wide<T>
  {
    n = 1;
  }
};
