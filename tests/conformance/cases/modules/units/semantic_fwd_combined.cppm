export module semantic_fwd_combined;
export extern "C++" {
  template<class T>
    requires(sizeof(T) > 1 && alignof(T) > 1)
  int f(T n) noexcept(sizeof(T) < 8)
    requires(sizeof(T) < 8);
}
