export module attach_global_non_type;
export extern "C++" {
  template<int N> int val() { return N; }
}
