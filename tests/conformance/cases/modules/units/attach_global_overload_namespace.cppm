export module attach_global_overload_namespace;
export extern "C++" {
  namespace n {
  template<class T> T id(T n) { return n; }
  } // namespace n
}
