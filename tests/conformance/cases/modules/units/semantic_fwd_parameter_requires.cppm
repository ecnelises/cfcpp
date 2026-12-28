export module semantic_fwd_parameter_requires;
export extern "C++" {
  template<class T>
  int f(T n)
    requires(sizeof(n) > 1);
}
