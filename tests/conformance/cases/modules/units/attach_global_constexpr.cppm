export module attach_global_constexpr;
export extern "C++" {
  template<class T> constexpr int f(T n) { return int(n); }
}
