export module semantic_fwd_fallback;
export extern "C++" {
  template<class T>
  int f(T)
    requires(sizeof(T) > 1);
  int f(char n) { return 1; }
}
