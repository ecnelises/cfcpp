export module attach_global_deduced_default;
export extern "C++" {
  template<class T = int> T f(int n) { return T(n); }
}
