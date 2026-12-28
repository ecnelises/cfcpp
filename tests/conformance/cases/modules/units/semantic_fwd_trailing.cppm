export module semantic_fwd_trailing;
export extern "C++" {
  template<class T>
  int f(T)
    requires(sizeof(T) + 1 > 2);
}
