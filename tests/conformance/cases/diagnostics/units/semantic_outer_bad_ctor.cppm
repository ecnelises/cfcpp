export module semantic_outer_bad_ctor;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  int result;
  X(int)
    requires A<T>
  {
    result = 1;
  }
  X(int)
    requires(A<int> && true)
  {
    result = 42;
  }
};
