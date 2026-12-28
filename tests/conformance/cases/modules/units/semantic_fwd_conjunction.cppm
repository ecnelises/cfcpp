export module semantic_fwd_conjunction;
export extern "C++" {
  template<class T> int f(T) noexcept(sizeof(T) == 4 && alignof(T) == 4);
}
